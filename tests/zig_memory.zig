// SPDX-License-Identifier: MPL-2.0
// The fixture exercises failure paths without requiring a device or a timeout.
const std = @import("std");
const kore = @import("kore");
const c = kore.abi;
const expect = std.testing.expect;
const expectError = std.testing.expectError;

var storage: [6 * 4096]u8 align(4096) = undefined;
var active: ?*kore.DeviceArena = null;
var result: c.KoreAccelStatus = 0;
var releases: usize = 0;
var submissions: usize = 0;

export fn kore_accel_alloc(len: usize, out: [*c][*c]u8) c.KoreAccelStatus {
    if (len > storage.len) return c.KORE_ACCEL_MEMORY;
    out.* = &storage;
    return c.KORE_ACCEL_OK;
}

export fn kore_accel_free(base: [*c]u8) c.KoreAccelStatus {
    if (base != &storage[0]) @panic("wrong release pointer");
    releases += 1;
    return result;
}

fn submit(base: [*c]u8, program: [*c]const u8, len: usize, bindings: [*c]const c.KoreAccelBinding, count: usize) c.KoreAccelStatus {
    if (base != &storage[0] or len != 3 or program[0] != 123 or count != 1 or
        bindings[0].bytes != 32 or bindings[0].access != c.KORE_ACCEL_READ) @panic("bad launch");
    if (active.?.gpuAllocator().alloc(u8, 1)) |_| @panic("busy allocation") else |_| {}
    if (active.?.deinit()) @panic("busy release") else |err| if (err != error.Busy) @panic("bad state");
    submissions += 1;
    return result;
}

export fn kore_gpu_run(base: [*c]u8, launch: [*c]const c.KoreGpuLaunch, program: [*c]const u8, len: usize, bindings: [*c]const c.KoreAccelBinding, count: usize) c.KoreAccelStatus {
    if (launch.*.timeout_ns != 1000) @panic("bad timeout");
    return submit(base, program, len, bindings, count);
}

export fn kore_npu_run(base: [*c]u8, kind: u32, program: [*c]const u8, len: usize, bindings: [*c]const c.KoreAccelBinding, count: usize) c.KoreAccelStatus {
    if (kind != 7) @panic("bad kind");
    return submit(base, program, len, bindings, count);
}

test "one owner, disjoint pages, exact bounds and retryable release" {
    var arena: kore.DeviceArena = .{};
    try expectError(error.InvalidArgument, arena.init(0));
    try expectError(error.OutOfMemory, arena.init(storage.len + 1));
    try arena.init(4 * 4096);
    var copy = arena;
    try expectError(error.InvalidOwner, copy.deinit());
    try expectError(error.InvalidOwner, arena.init(1));
    const gpu = arena.gpuAllocator();
    const npu = arena.npuAllocator();
    _ = try gpu.alloc(u8, 1);
    const tensor = try npu.alloc(u8, 13);
    const port = try arena.binding(tensor, .read_write);
    try expect(port.offset == 4096 and port.bytes == 13 and port.access == c.KORE_ACCEL_READ_WRITE);
    const next = try gpu.alloc(u64, 1);
    try expect(@intFromPtr(next.ptr) == @intFromPtr(&storage) + 8192);
    try expectError(error.InvalidArgument, arena.binding("outside", .read));
    try expectError(error.InvalidArgument, arena.binding(tensor[0..0], .read));
    try expectError(error.InvalidArgument, arena.binding(storage[8192..8201], .write));
    try expect(npu.rawAlloc(std.math.maxInt(usize), .@"1", 0) == null);
    _ = try npu.alloc(u8, 4096);
    try expectError(error.OutOfMemory, gpu.alloc(u8, 1));
    result = c.KORE_ACCEL_BUSY;
    try expectError(error.Busy, arena.deinit());
    result = c.KORE_ACCEL_OK;
    try arena.deinit();
    try expectError(error.InvalidOwner, arena.deinit());
    try expectError(error.OutOfMemory, npu.alloc(u8, 1));
}

test "GPU sub-page padding and exact capacity" {
    result = c.KORE_ACCEL_OK;
    var arena: kore.DeviceArena = .{};
    try arena.init(4096);
    defer arena.deinit() catch @panic("release failed");
    const gpu = arena.gpuAllocator();
    _ = try gpu.alloc(u8, 1);
    const word = try gpu.alloc(u64, 1);
    try expect(@intFromPtr(word.ptr) == @intFromPtr(&storage) + 8);
    const aligned = gpu.rawAlloc(16, .@"64", 0) orelse return error.OutOfMemory;
    try expect(@intFromPtr(aligned) == @intFromPtr(&storage) + 64);
    _ = try gpu.alloc(u8, 4096 - 80);
    try expectError(error.OutOfMemory, gpu.alloc(u8, 1));
}

var program_failure: bool = false;
var program_allocations: usize = 0;
var program_frees: usize = 0;

export fn kore_program_alloc(len: usize, alignment: usize) ?*anyopaque {
    if (len != 16 or alignment != 64) @panic("bad program allocation");
    program_allocations += 1;
    if (program_failure) return null;
    return @ptrCast(&storage[0]);
}

export fn kore_alloc_free(data: ?*anyopaque) void {
    if (data != @as(?*anyopaque, @ptrCast(&storage[0]))) @panic("wrong program release pointer");
    program_frees += 1;
}

test "program allocator forwards alignment, failure and free" {
    program_failure = false;
    defer program_failure = false;
    program_allocations = 0;
    program_frees = 0;
    const heap = kore.programAllocator;
    const bytes = heap.rawAlloc(16, .@"64", 0) orelse return error.OutOfMemory;
    try expect(@intFromPtr(bytes) == @intFromPtr(&storage));
    heap.rawFree(bytes[0..16], .@"64", 0);
    program_failure = true;
    try expect(heap.rawAlloc(16, .@"64", 0) == null);
    try expect(program_allocations == 2 and program_frees == 1);
}

test "reject mapped metadata, block reentrancy and abandon both views on quarantine" {
    for ([_]u32{ c.KORE_ACCEL_QUARANTINED, 0xffff }) |failure| {
        var arena: kore.DeviceArena = .{};
        try arena.init(storage.len);
        active = &arena;
        defer active = null;
        defer result = c.KORE_ACCEL_OK;
        const before = releases;
        const gpu = arena.gpuAllocator();
        const npu = arena.npuAllocator();
        const bytes = try npu.alloc(u8, 32);
        const program = [_]u8{ 123, 0, 0 };
        const ports = [_]c.KoreAccelBinding{try arena.binding(bytes, .read)};
        const launch: c.KoreGpuLaunch = .{ .timeout_ns = 1000 };
        const mapped = try gpu.alloc(c.KoreAccelBinding, 1);
        mapped[0] = ports[0];
        const start = submissions;
        try expectError(error.InvalidArgument, arena.runGpu(launch, bytes, &ports));
        try expectError(error.InvalidArgument, arena.runNpu(7, &program, mapped));
        try expectError(error.InvalidArgument, arena.runNpu(7, &program, &.{.{ .offset = std.math.maxInt(u64), .bytes = 1 }}));
        try expect(submissions == start);
        try arena.runGpu(launch, &program, &ports);
        result = c.KORE_ACCEL_ARTIFACT;
        try expectError(error.Artifact, arena.runNpu(7, &program, &ports));
        result = failure;
        try expectError(if (failure == 0xffff) error.UnknownStatus else error.Quarantined, arena.runNpu(7, &program, &ports));
        try expectError(error.Quarantined, arena.runGpu(launch, &program, &ports));
        try expectError(error.Quarantined, arena.deinit());
        try expectError(error.OutOfMemory, npu.alloc(u8, 1));
        try expectError(error.OutOfMemory, gpu.alloc(u8, 1));
        try expect(releases == before and submissions == start + 3);
    }
}

test "translated inline operations" {
    try expect(c.htons(0x1234) == 0x3412 and c.ntohs(0x3412) == 0x1234);
    try expect(c.htonl(0xfedcba98) == 0x98badcfe and c.ntohl(0x98badcfe) == 0xfedcba98);
    try expect(c.WIFEXITED(@as(c_int, 0)) and !c.WIFSIGNALED(0) and c.WIFSIGNALED(9));
    try expect(c.WIFSTOPPED(0x137f));
    try expect(c.S_ISREG(@as(c_uint, c.S_IFREG)));
    try expect(c.isfinite(@as(f32, 1)) and c.isnan(std.math.nan(f64)));
}
