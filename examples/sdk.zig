// SPDX-License-Identifier: MIT
//! Interactive smoke test. Run with +heap on a two-worker desktop image.
const std = @import("std");
const kore = @import("kore");
const c = kore.abi;

// Keep callback storage alive even if a region's completion is indeterminate.
var values: [128]u32 = @splat(0);

fn increment(_: ?*anyopaque, first: u32, end: u32) callconv(.c) void {
    for (values[first..end]) |*value| value.* += 1;
}

fn square(_: ?*anyopaque, i: u32) callconv(.c) u64 {
    return @as(u64, values[i]) * values[i];
}

fn add(a: u64, b: u64) callconv(.c) u64 {
    return a +% b;
}

fn parallel() bool {
    var dispatch: c.KoreDispatch = undefined;
    if (kore.spmd.width() == 0 or kore.spmd.dispatch_at(2, values.len, increment, null, &dispatch) != c.KORE_STATUS_OK) return false;
    if (dispatch.tiles != values.len or dispatch.workers == 0) return false;
    var region: ?*c.KoreSpmdRegion = null;
    if (kore.spmd.region_create(2, &region) != c.KORE_STATUS_OK) return false;
    if (kore.spmd.region_submit(region, 2, values.len, increment, null) != c.KORE_STATUS_QUEUED) {
        _ = kore.spmd.region_destroy(region);
        return false;
    }
    var status = kore.spmd.region_poll(region);
    if (status == c.KORE_STATUS_BUSY) status = kore.spmd.region_wait(region);
    if (status != c.KORE_STATUS_OK or kore.spmd.region_destroy(region) != c.KORE_STATUS_OK) return false;
    var sum: u64 = undefined;
    if (kore.spmd.reduce(values.len, 0, square, add, null, &sum) != c.KORE_STATUS_OK) return false;
    _ = c.printf("SPMD workers %u, sum %llu\n", dispatch.workers, @as(c_ulonglong, sum));
    return sum == 512 and kore.math.sqrt(@floatFromInt(sum / 2)) == 16;
}

// Endpoint sizing is local. Lending an endpoint requires a backend launch.
fn sound() bool {
    const shape: c.KoreAudioEndpointShape = .{
        .direction = c.KORE_AUDIO_PLAYBACK,
        .format = c.KORE_SOUND_FORMAT_S16LE,
        .channel_mask = c.KORE_AUDIO_CHANNELS_STEREO,
        .rate = c.KORE_SOUND_RATE,
        .ring_frames = 65536,
        .period_min = 8192,
        .period_max = 32768,
        .generation = 1,
        .name = "virtual-out".* ++ @as([5]u8, @splat(0)),
    };
    const bytes = kore.audio.endpoint_bytes(&shape);
    return bytes == c.KORE_AUDIO_RING_OFFSET + shape.ring_frames * c.KORE_SOUND_FRAME_BYTES;
}

fn discovery() bool {
    var info: c.KoreAccelInfo = undefined;
    const gpu = kore.gpu.query(&info);
    const npu = kore.npu.query(&info);
    _ = c.printf("GPU status %u, NPU status %u\n", gpu, npu);
    return (gpu == c.KORE_ACCEL_OK or gpu == c.KORE_ACCEL_UNAVAILABLE) and
        (npu == c.KORE_ACCEL_OK or npu == c.KORE_ACCEL_UNAVAILABLE) and
        kore.accel.query(c.KORE_ACCEL_GPU, &info) == gpu and
        kore.accel.query(c.KORE_ACCEL_NPU, &info) == npu;
}

fn tensors(arena: *kore.DeviceArena) !void {
    const gpu = arena.gpuAllocator();
    const npu = arena.npuAllocator();
    const pixels = try gpu.alloc(u32, 16);
    const left = try npu.alloc(f32, 8);
    const right = try npu.alloc(f32, 8);
    const out = try npu.alloc(f32, 8);
    @memset(pixels, 42);
    @memset(left, 2);
    @memset(right, 3);
    @memset(out, 0);
    const ports = [_]c.KoreAccelBinding{
        try arena.binding(std.mem.sliceAsBytes(left), .read),
        try arena.binding(std.mem.sliceAsBytes(right), .read),
        try arena.binding(std.mem.sliceAsBytes(out), .write),
    };
    for (ports, 1..) |port, i| {
        if (port.offset != i * 4096 or port.bytes != 32 or port.reserved != 0) return error.BadBinding;
    }
    // Invalid formats exercise both native submission boundaries without
    // executing a package, even when the launch includes a device grant.
    const bad = [_]u8{0};
    if (arena.runGpu(.{ .timeout_ns = 1 }, &bad, &ports)) {
        return error.AcceptedInvalidLaunch;
    } else |err| if (err != error.InvalidArgument) return err;
    if (arena.runNpu(0, &bad, &ports)) {
        return error.AcceptedInvalidLaunch;
    } else |err| if (err != error.InvalidArgument) return err;
    _ = c.puts("invalid GPU and NPU formats rejected");
    if (pixels[0] != 42 or left[0] != 2 or right[0] != 3 or out[0] != 0) return error.Overlap;
}

export fn main(argc: c_int, argv: [*c][*c]u8, _: [*c][*c]u8) c_int {
    var reading: c.KoreClockReading = undefined;
    if (kore.time.uptime(&reading) != c.KORE_STATUS_OK or reading.@"error" != c.KORE_CLOCK_ERROR_NONE) return 1;
    const allocator = kore.programAllocator;
    if (argc == 3) {
        @import("device-copy.zig").run(allocator, argv[1], argv[2]) catch |err| {
            _ = c.puts(@errorName(err).ptr);
            return 10;
        };
        _ = c.puts("device copy passed");
        return 0;
    }
    if (argc != 1) return 11;
    const scratch = allocator.alloc(u8, 64) catch return 2;
    defer allocator.free(scratch);
    if (kore.random.fill(scratch.ptr, scratch.len) != c.KORE_RANDOM_STATUS_OK) return 3;
    _ = c.puts("clock and program heap passed");
    var mutex = c.PTHREAD_MUTEX_INITIALIZER;
    if (c.pthread_mutex_lock(&mutex) != 0 or c.pthread_mutex_unlock(&mutex) != 0 or
        c.pthread_mutex_destroy(&mutex) != 0) return 12;
    _ = c.puts("pthread mutex passed");
    if (!parallel()) return 4;
    if (!sound()) return 13;
    _ = c.puts("VIO sound endpoint size passed");
    if (!discovery()) return 5;

    var arena: kore.DeviceArena = .{};
    arena.init(4 * 4096) catch |err| {
        _ = c.puts(@errorName(err).ptr);
        return 6;
    };
    tensors(&arena) catch |err| {
        if (err == error.Quarantined or err == error.UnknownStatus) return 7;
        arena.deinit() catch return 7;
        return 8;
    };
    arena.deinit() catch return 9;
    _ = c.puts("mapped GPU and NPU allocators passed");
    return 0;
}
