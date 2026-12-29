# Native development with Zig on Kore

Use `zig cc` for C and `zig c++` for hosted C++20. Both drivers use
Clang, LLVM and LLD. The native toolchain targets x86-64 Kore and
includes a sysroot with headers, startup objects and libraries.
You can build C and C++ from your project directory. For [Zig source
builds](zig.md) you also need Zig's library directory and a writable cache.

## Check your installation

In a Kore terminal, run

```sh
zig version
zig help
```

These examples target Zig 0.16.0. Check the help output for `cc`, `c++`
and `ld.lld`. A version number alone does not identify which driver
features are present.

This repository ships source only. If `zig` is missing, ask your Kore
image provider for a matching native toolchain. The compiler needs
x86-64-v3 with YMM state enabled and a compatible launcher and Libkore.
If you have a verified Kore compiler file named `zig`, check that the
command name is free, then run `sys::exec.ctl install zig` in the folder
containing the file. Repeat the checks above.

## Compile a C program

In a terminal at the devkit root, build the [atomic test](../examples/atomic.c).
Use a free output and command name.

```sh
+heap zig cc -O2 -Iinclude examples/atomic.c -o atomic-sdk
sys::exec.ctl install atomic-sdk
atomic-sdk
```

Expect `C11 atomics and float limits passed`. Stop if a step fails.
Check the first diagnostic before retrying so you never install stale output.

| Option | When to use it |
| --- | --- |
| `+heap` | Lend memory for one command. Type this launch request in a Kore console. |
| `-O2` | Optimize a normal build. Use `-O0` for a quick iteration or `-Os` or `-Oz` to optimize for size. |
| `-Iinclude` | Use the headers in this checkout. Check the [runtime exports](availability.md) if the headers are newer than the installed system. |
| `-march=x86-64-v3` | Enable AVX2 and other v3 features for a compatible target. Generated C and C++ code defaults to baseline x86-64. |
| `-c` | Produce an object for a later link. Compile one source file per invocation. |

Link objects with `zig ld.lld`. For [hosted C++](hosted-cpp.md), add
`-lc++` when linking separately. The [two-file example](spica.md)
shows explicit commands and response files. Newer drivers support
nested `@file` arguments relative to the launch folder.

The native driver supports optimization through `-O3`. The port excludes
arbitrary host linker switches, other targets, LTO and full upstream
`zig build` orchestration.

## Build C with TCC

For quick C experiments, low-memory machines or images without Zig,
use the system TCC if installed. Run `tcc -h` for supported options.
For the [hello example](../examples/hello.c),
the compile, install and run sequence is

```sh
tcc -Iinclude examples/hello.c -o hello-tcc
sys::exec.ctl install hello-tcc
hello-tcc
```

Check compiler-specific features before switching a larger project.
For example, the atomic test above depends on C11 macros that vary by
toolchain. For multiple C files, TCC accepts a list of sources in one command.
The [Spica guide](spica.md) shows an equivalent TCC response file.
Pip's built-in `cc` shortcut only accepts one C source.
