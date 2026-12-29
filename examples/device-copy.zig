// SPDX-License-Identifier: MIT
//! Optional device path in sdk.zig. Supply a trusted copy package as in device-copy.c.
const std = @import("std");
const kore = @import("kore");
const c = kore.abi;

fn load(heap: std.mem.Allocator, path: [*c]const u8, limit: u64) ![]u8 {
    const fd = c.openat(c.AT_FDCWD, path, c.O_RDONLY);
    if (fd < 0) return error.Open;
    defer _ = c.close(fd);
    var stat: c.struct_stat = undefined;
    if (c.fstat(fd, &stat) != 0 or !c.S_ISREG(stat.st_mode) or stat.st_size <= 0 or stat.st_size > limit)
        return error.InvalidPackage;
    const data = try heap.alloc(u8, @intCast(stat.st_size));
    errdefer heap.free(data);
    var offset: usize = 0;
    while (offset < data.len) {
        const n = c.read(fd, data.ptr + offset, data.len - offset);
        if (n <= 0) return error.Read;
        offset += @intCast(n);
    }
    return data;
}

fn copy(arena: *kore.DeviceArena, format: u32, data: []const u8) !void {
    const buffers = if (format == 0) arena.npuAllocator() else arena.gpuAllocator();
    const input = try buffers.alloc(u8, 4096);
    const output = try buffers.alloc(u8, 4096);
    for (input, 0..) |*byte, i| byte.* = @truncate(i + 1);
    @memset(output, 0);
    const ports = [_]c.KoreAccelBinding{
        try arena.binding(input, .read),
        try arena.binding(output, .write),
    };
    if (format == 0) {
        try arena.runNpu(c.KORE_NPU_VPUX_ELF, data, &ports);
    } else {
        try arena.runGpu(.{ .format = format, .timeout_ns = 1_000_000_000 }, data, &ports);
    }
    if (c.memcmp(input.ptr, output.ptr, input.len) != 0) return error.Mismatch;
}

pub fn run(heap: std.mem.Allocator, device: [*c]const u8, path: [*c]const u8) !void {
    const format: u32 = if (c.strcmp(device, "xe") == 0)
        c.KORE_GPU_XE_NATIVE
    else if (c.strcmp(device, "amd") == 0)
        c.KORE_GPU_AMD_NATIVE
    else if (c.strcmp(device, "vpux") == 0)
        0
    else
        return error.UnknownDevice;
    var info: c.KoreAccelInfo = undefined;
    const status = if (format == 0) kore.npu.query(&info) else kore.gpu.query(&info);
    if (status != c.KORE_ACCEL_OK or info.ring_abi == 0 or info.max_bindings < 2 or info.max_buffer_bytes < 8192)
        return error.NoDevice;
    const data = try load(heap, path, info.max_artifact_bytes);
    defer heap.free(data);
    var arena: kore.DeviceArena = .{};
    try arena.init(8192);
    copy(&arena, format, data) catch |err| {
        if (err != error.Quarantined and err != error.UnknownStatus) try arena.deinit();
        return err;
    };
    try arena.deinit();
}
