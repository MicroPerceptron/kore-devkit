# Choosing a compiler on Kore

Use TCC for C on an image that provides it. Run `tcc -h` for the installed
options. From the devkit root, `-Iinclude` selects these headers. The compiler
and system libraries still determine what can link and run.

## Native Zig, Clang and LLD

The examples below assume a separately installed Kore toolchain with
Zig 0.16.0, Clang and LLD on x86-64-v3. Check `zig version` and `zig help`.
The native C and C++ drivers use an embedded sysroot. They can run outside
the compiler folder. [Zig source builds](zig.md) also need the Zig library
and a writable cache.

In a Kore terminal at the devkit root, build the [atomic test](../examples/atomic.c).
Use a free output and command name.

```sh
+heap zig cc -O2 -Iinclude examples/atomic.c -o atomic-sdk
sys::exec.ctl install atomic-sdk
atomic-sdk
```

Expect `C11 atomics and float limits passed`. The `+heap` prefix lends
memory to this invocation. Use a console that can grant it. The CPU
target for generated C and C++ code defaults to baseline x86-64.
Select `-march=x86-64-v3` only for machines with the required CPU
features and enabled YMM state.

Compile one source at a time. Use `-c` to make objects, then link them
with `zig ld.lld`. For [hosted C++](hosted-cpp.md) add `-lc++` when
linking separately. See the [two-file walkthrough](spica.md) for both
explicit arguments and response files. Drivers with response support
expand nested `@file` arguments relative to the launch directory.

The native driver supports optimization through `-O3`, `-Os` and `-Oz`.
Its interface excludes arbitrary host linker switches, other targets,
LTO and the full upstream `zig build` workflow. Inspect diagnostics and
check the [runtime requirements](availability.md) when changing images.
