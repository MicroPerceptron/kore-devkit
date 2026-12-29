# Parallel work and math

Use [threads](posix.md) for independent lifetimes. Use the
[SPMD calls](../include/kore.h) when workers run the same code on different
parts of a data set. Call from a thread that can block. Never jump out of
a callback, cancel its worker, nest a dispatch or retain a borrowed pointer.

## Joined operations

`kore_spmd_dispatch` chooses a width. `kore_spmd_dispatch_at` takes a nonzero
requested width. The runtime limits it to the tile count and worker ceiling.
Admission can still fail. Read the actual width and tile count from
`KoreDispatch` only on success. `kore_spmd_width()` is a sizing hint, with
zero meaning unavailable. It reserves no workers.

The callback receives the user pointer and a half-open range `[first, end)`.
Write only that range or synchronize shared accesses. No worker retains the
borrow after a successful return. A refusal before launch runs no callbacks.

[parallel.c](../examples/parallel.c) maps each tile to a squared integer
and sums the results with `kore_spmd_reduce`. For a specific width, use
`kore_spmd_reduce_at`. Use an associative combine function and its two-sided
identity. Grouping can change with width. Empty input returns the identity.
Only one reduction may own the partial results at a time. Check the return
status before reading the output.

## Reuse workers

[resident.c](../examples/resident.c) runs three passes on two workers.
Founding requires enough worker budget and channels to park idle workers.
One C region may be live per process. Keep its handle on the creating thread.

1. Create a region with the desired width. A refused creation publishes no handle.
2. Submit one job with an active width from one through the smaller of the
   tile count and founded width. `KORE_STATUS_QUEUED` starts the borrow.
3. Do independent work. Poll once or wait. `KORE_STATUS_BUSY` from poll
   leaves the job in flight. Only `KORE_STATUS_OK` from poll or wait consumes
   completion and releases the callback data. Never wait twice for one job.
4. Submit again or destroy the idle region. A pending completion prevents
   destruction. A successful destroy joins the workers and invalidates the handle.
   If completion is quarantined, keep storage alive until process termination.

## Math

[math.h](../include/math.h) supplies 48 operations in each of `float` and
`double` precision. Use ordinary C names such as `sqrt`, `sinf`, `hypot`,
`fma` and `frexp`. Address-taking works. The declarations select the matching
libkore symbols at link time. A matching system library is required, with
no additional linker option. Precompiled objects that expect a separate
libm must be rebuilt against this header.

```sh
+heap zig cc -O2 -Iinclude examples/parallel.c -o length
sys::exec.ctl install length
length
```

Use `isfinite`, `isinf`, `isnan`, `isnormal`, `signbit` and `fpclassify`
with binary32 or binary64 values. The macros evaluate the argument once.
`NAN`, `INFINITY`, `HUGE_VAL` and `HUGE_VALF` are available. Check the
returned value directly. This subset makes no guarantees about math
`errno`, floating-point exception flags, dynamic rounding modes or
`long double`. See the [full list](api.md).
