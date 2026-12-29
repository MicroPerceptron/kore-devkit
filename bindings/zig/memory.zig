// SPDX-License-Identifier: MPL-2.0
//! Main-thread allocation for Kore programs. See docs/zig.md for loan lifetimes.
const std = @import("std");
const c = @import("abi.zig");
const Allocator = std.mem.Allocator;
const Alignment = std.mem.Alignment;

/// Grows through the program's memory loan on a miss. Use from main only.
pub const programAllocator: Allocator = .{
    .ptr = undefined, // The program heap needs no per-allocator context.
    .vtable = &.{
        .alloc = programAlloc,
        .free = programFree,
        .remap = Allocator.noRemap,
        .resize = Allocator.noResize,
    },
};

fn programAlloc(_: *anyopaque, len: usize, alignment: Alignment, _: usize) ?[*]u8 {
    return @ptrCast(c.kore_program_alloc(len, alignment.toByteUnits()) orelse return null);
}

fn programFree(_: *anyopaque, memory: []u8, _: Alignment, _: usize) void {
    c.kore_alloc_free(memory.ptr);
}

/// One address-stable owner, one CPU mapping, one cursor for both device views.
/// No device virtual address crosses the API. Libkore imports the mapping at run time.
/// Main thread only. All slices/allocators expire together on release or quarantine.
pub const DeviceArena = struct {
    const Self = @This();
    const page = 4096; // XDNA import granule, independent of host page size.
    const State = enum { empty, idle, busy, quarantined, released };
    pub const Access = enum(u32) {
        read = c.KORE_ACCEL_READ,
        write = c.KORE_ACCEL_WRITE,
        read_write = c.KORE_ACCEL_READ_WRITE,
    };
    pub const Error = error{
        InvalidArgument,
        Unavailable,
        Busy,
        OutOfMemory,
        Query,
        Artifact,
        Setup,
        Execution,
        Quarantined,
        RingUnavailable,
        UnknownStatus,
        InvalidOwner,
    };

    owner: ?*Self = null,
    state: State = .empty,
    mapped: []u8 = &.{},
    used: usize = 0,

    /// Initialize a fresh .{} in place, outside the accelerator memory.
    pub fn init(self: *Self, len: usize) Error!void {
        if (self.state != .empty) return error.InvalidOwner;
        if (len == 0 or len > std.math.maxInt(isize)) return error.InvalidArgument;
        var ptr: [*c]u8 = null;
        self.owner = self;
        self.state = .busy;
        try self.finish(c.kore_accel_alloc(len, &ptr), .empty);
        self.mapped = ptr[0..len];
        self.state = .idle;
    }

    fn idle(self: *Self) Error!void {
        if (self.owner != self) return error.InvalidOwner;
        switch (self.state) {
            .idle => {},
            .busy => return error.Busy,
            .quarantined => return error.Quarantined,
            else => return error.InvalidOwner,
        }
    }

    fn finish(self: *Self, status: c.KoreAccelStatus, next: State) Error!void {
        self.state = next;
        switch (status) {
            c.KORE_ACCEL_OK => return,
            c.KORE_ACCEL_INVALID_ARGUMENT => return error.InvalidArgument,
            c.KORE_ACCEL_UNAVAILABLE => return error.Unavailable,
            c.KORE_ACCEL_BUSY => return error.Busy,
            c.KORE_ACCEL_MEMORY => return error.OutOfMemory,
            c.KORE_ACCEL_QUERY => return error.Query,
            c.KORE_ACCEL_ARTIFACT => return error.Artifact,
            c.KORE_ACCEL_SETUP => return error.Setup,
            c.KORE_ACCEL_EXECUTION => return error.Execution,
            c.KORE_ACCEL_RING_UNAVAILABLE => return error.RingUnavailable,
            else => {
                // Retirement cannot be assumed on an unknown future status.
                // Forget the entire mapping without reading or releasing it.
                self.state = .quarantined;
                self.mapped = &.{};
                return if (status == c.KORE_ACCEL_QUARANTINED) error.Quarantined else error.UnknownStatus;
            },
        }
    }

    pub fn deinit(self: *Self) Error!void {
        try self.idle();
        self.state = .busy;
        try self.finish(c.kore_accel_free(self.mapped.ptr), .idle);
        self.state = .released;
        self.mapped = &.{};
    }

    /// Individual frees never reclaim space. Release the whole arena with deinit.
    pub fn gpuAllocator(self: *Self) Allocator {
        return self.view(false);
    }

    /// Separate tensors occupy disjoint pages. Bind only the logical byte count.
    pub fn npuAllocator(self: *Self) Allocator {
        return self.view(true);
    }

    fn view(self: *Self, comptime tensor: bool) Allocator {
        return .{
            .ptr = self,
            .vtable = &.{
                .alloc = if (tensor) allocTensor else allocBuffer,
                .free = Allocator.noFree,
                .resize = Allocator.noResize,
                .remap = Allocator.noRemap,
            },
        };
    }

    fn allocBuffer(ctx: *anyopaque, len: usize, alignment: Alignment, _: usize) ?[*]u8 {
        const self: *Self = @ptrCast(@alignCast(ctx));
        return self.reserve(len, alignment.toByteUnits());
    }

    fn allocTensor(ctx: *anyopaque, len: usize, alignment: Alignment, _: usize) ?[*]u8 {
        const self: *Self = @ptrCast(@alignCast(ctx));
        if (len > std.math.maxInt(usize) - (page - 1)) return null;
        return self.reserve(std.mem.alignForward(usize, len, page), @max(page, alignment.toByteUnits()));
    }

    fn reserve(self: *Self, len: usize, alignment: usize) ?[*]u8 {
        self.idle() catch return null;
        const remaining = self.mapped.len - self.used;
        const address = @intFromPtr(self.mapped.ptr) + self.used;
        const padding = (0 -% address) & (alignment - 1);
        if (padding > remaining or len > remaining - padding) return null;
        const start = self.used + padding;
        self.used = start + len;
        return self.mapped.ptr + start;
    }

    pub fn binding(self: *Self, bytes: []const u8, access: Access) Error!c.KoreAccelBinding {
        try self.idle();
        const offset = @intFromPtr(bytes.ptr) -% @intFromPtr(self.mapped.ptr);
        if (bytes.len == 0 or offset > self.used or bytes.len > self.used - offset)
            return error.InvalidArgument;
        return .{ .offset = offset, .bytes = bytes.len, .access = @intFromEnum(access), .reserved = 0 };
    }

    fn overlaps(self: *Self, bytes: []const u8) bool {
        const a = @intFromPtr(self.mapped.ptr);
        const b = @intFromPtr(bytes.ptr);
        return if (a <= b) b - a < self.mapped.len else a - b < bytes.len;
    }

    fn check(self: *Self, program: []const u8, bindings: []const c.KoreAccelBinding) Error!void {
        try self.idle();
        if (self.overlaps(program) or self.overlaps(std.mem.sliceAsBytes(bindings))) return error.InvalidArgument;
        for (bindings) |b| {
            if (b.bytes == 0 or b.offset > self.used or b.bytes > self.used - b.offset)
                return error.InvalidArgument;
        }
    }

    /// Stop all CPU access until return. Consume results only on success.
    pub fn runGpu(self: *Self, launch: c.KoreGpuLaunch, program: []const u8, bindings: []const c.KoreAccelBinding) Error!void {
        try self.check(program, bindings);
        var spec = launch; // Copy to host stack even when the caller supplied mapped storage.
        self.state = .busy;
        try self.finish(c.kore_gpu_run(self.mapped.ptr, &spec, program.ptr, program.len, bindings.ptr, bindings.len), .idle);
    }

    pub fn runNpu(self: *Self, kind: u32, program: []const u8, bindings: []const c.KoreAccelBinding) Error!void {
        try self.check(program, bindings);
        self.state = .busy;
        try self.finish(c.kore_npu_run(self.mapped.ptr, kind, program.ptr, program.len, bindings.ptr, bindings.len), .idle);
    }
};
