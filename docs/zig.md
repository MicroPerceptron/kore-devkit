# Zig on Kore

Use Zig 0.16.0. Import [kore.zig](../bindings/zig/kore.zig) as a module.
The SDK ships the [ABI declarations](../bindings/zig/abi.zig) as Zig source.
Using them requires no C translator, host compiler, network or OS checkout.
They target the same little-endian LP64 platforms as the C headers. The
[native compiler](toolchain.md) runs on x86-64-v3 Kore.

## Build and run

Use a separately installed Kore build of Zig. Place its `lib/` and
writable `cache/` under `zig/` next to `bindings/`, as specified in
[the response file](../examples/sdk.rsp). In the devkit root, use
fresh output and command names.

```sh
+heap zig build-obj @examples/sdk.rsp
+heap zig ld.lld sdk.o -o zsdk
sys::exec.ctl install zsdk
+heap zsdk
```

[Kore's compiler options](../examples/sdk.rsp) select the self-hosted
backend and import the module with `--dep kore -Mroot=examples/sdk.zig
-Mkore=bindings/zig/kore.zig`. Change the root and output path for your
program. The embedded LLD driver supplies startup files and links the native object.
Export a C main and use `callconv(.c)` for callbacks.

[The example](../examples/sdk.zig) checks uptime, program allocation, random
bytes, a pthread mutex, joined and resident SPMD work, reduction, math,
device discovery, mapped buffers and rejection of invalid launch formats. Use a launch supporting two workers and a heap loan. Expect
a sum of 512 and the allocator success message. Status 2 means the program
has no usable device of that kind. This path needs no physical accelerator.

## Find a declaration

```zig
const kore = @import("kore");
const c = kore.abi;
```

- Look up any name in the [C reference](api.md) under `c`, including
  `c.openat`, `c.dlopenat`, `c.pthread_create`, `c.KoreAccelInfo` and
  VIO registers (`c.KoreVioRegisters`) and packed messages such as
  `c.kore_sound_request` and `c.kore_sound_response`. The same [availability rules](availability.md)
  apply. Unused declarations impose no link dependency.
- Short names such as `kore.gpu.query`, `kore.npu.run`, `kore.accel.alloc`,
  `kore.audio.endpoint_bytes`, `kore.spmd.region_submit`, `kore.thread.create` and `kore.vlm` group the
  corresponding `kore_*` calls. Both `kore.math.sqrt` and `c.sqrt` resolve
  to the runtime's `kore_math_sqrt`. Raw calls retain C pointers, ownership
  and status codes. Read out parameters only after success.
- Use `c.errno().*`, `c.PTHREAD_CANCELED()` and explicit cleanup nodes with
  `c.pthread_cleanup_push` and `c.pthread_cleanup_pop`. Use `kore.alloc`
  for the optional allocation aliases. Use Zig syntax for boolean operators,
  `@offsetOf` and variadics, and the actual `st_atim.tv_sec` fields for
  stat timestamps. Cast variadic arguments to their promoted C types.
- For [SPMD](compute.md), keep the callback and user storage live until
  the joined call returns or a poll or wait consumes a successful completion.
  Give each worker a disjoint range. A busy poll keeps the loan outstanding.

## Choose storage

[The allocators](../bindings/zig/memory.zig) implement `std.mem.Allocator`.
Use them from main. The program allocator is a constant. Keep the device
arena in place while any of its views are live.

```zig
fn prepare() !void {
    const heap = kore.programAllocator;
    const ports = try heap.alloc(c.KoreAccelBinding, 2);
    defer heap.free(ports);

    var arena: kore.DeviceArena = .{};
    try arena.init(4 * 4096);
    defer arena.deinit() catch |err| {
        _ = c.puts(@errorName(err).ptr);
    };
    const pixels = try arena.gpuAllocator().alloc(u8, 128);
    const tensor = try arena.npuAllocator().alloc(u8, 32);
    @memset(pixels, 0);
    @memset(tensor, 0);
    ports[0] = try arena.binding(pixels, .read);
    ports[1] = try arena.binding(tensor, .write);
    _ = c.printf("tensor offset %llu\n", @as(c_ulonglong, ports[1].offset));
}
```

The program heap can grow through a memory loan. Keep packages and binding
arrays there or on the stack. The two device views share **one** CPU
mapping and a single allocation cursor. GPU buffers honor the requested
alignment. Each NPU allocation starts on at least a 4096-byte boundary and
reserves whole pages so adjacent XDNA imports stay disjoint. Count padding
when sizing the arena. Bind the logical slice, using `std.mem.sliceAsBytes`
for typed tensors. The program supplies an offset, length and access mode.
The runtime and device service handle each device's own address space at
submission. Allocation grants no device access and exposes no IOVA.

- Initialize a fresh owner in place. Never copy it, reset it while live,
  or mix raw release or submission with its methods. Individual frees do
  not reclaim space. Release the whole idle arena with `try arena.deinit()`.
- Pass only initialized, live allocations to `binding`. It checks bounds
  within the used prefix. It tracks no per-allocation metadata. Keep views
  and all CPU accesses idle during `runGpu` or `runNpu`. The calls are
  synchronous. Consume outputs only after success. Never replay a timeout.
- A quarantine or unknown status disables both views. Immediately discard
  every outstanding slice and allocator. Even a Zig free may overwrite a
  slice. The owner refuses further submissions and release without calling
  the runtime. On an ordinary failure release the idle arena.

## Run a device package

[device-copy.zig](../examples/device-copy.zig) is compiled into `zsdk`.
Supply a trusted package that copies 4096 bytes from input to output
as described in [the device guide](devices.md). Launch with the appropriate
device grant, readable package and heap loan. Pass `xe`, `amd` or `vpux`
and a path, for example `+heap zsdk xe copy.bin` when the GPU grant is
already present. The example checks the device limits, loads the artifact
through a descriptor and compares the result after retirement. XDNA uses
a separate three-port contract shown by the tensor layout in the smoke test.
No device package is included.

## Check an extracted SDK on a development host

Run `python3 tests/check_zig.py` with Zig 0.16.0, Clang and llvm-nm or
a multi-target nm. It checks the public names, target layouts and object
references for all three architectures, builds the example with the x86
backend and exercises failure handling with a host fixture. Use the commands
above for real on-Kore execution.
