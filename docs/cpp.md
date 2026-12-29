# Freestanding C++17

All [public C headers](api.md) can be included directly from C++17. Use the
same grants, layouts and lifetime rules as a C caller. For the virtual
accelerator device record, C++ spells the C field `class` as `device_class`.
Both names refer to the 16-bit field at byte 16.

For a native build on x86-64-v3 Kore, use [`zig c++`](../README.md).
The steps below cover cross-compiling a freestanding object on another machine.

Compile [hello.cc](../examples/hello.cc) on a development host with Clang
from the SDK directory. For an x86-64 guest, run

```sh
clang++ -target x86_64-unknown-none-elf -mno-red-zone -std=c++17 \
  -ffreestanding -nostdinc -Iinclude -fPIC -O2 -fno-exceptions -fno-rtti \
  -fno-stack-protector -c examples/hello.cc -o hello.o
```

For AArch64 replace the target with `aarch64-unknown-none-elf` and drop
`-mno-red-zone`. For RV64GC use `riscv64-unknown-none-elf` and replace
`-mno-red-zone` with `-march=rv64gc -mabi=lp64d`.

Transfer the object to a matching Kore system. From its directory on
x86-64-v3 Kore, use the [native linker](toolchain.md).

```sh
+heap zig ld.lld hello.o -o hello-cpp
sys::exec.ctl install hello-cpp
hello-cpp
```

For a target with a matching TCC installation, the equivalent link
command is `tcc hello.o -o hello-cpp`.

The startup code looks up `main` by its unmangled name. In freestanding
C++, declare it with `extern "C"`. Hosted C++ supplies that linkage
automatically. [hello.cc](../examples/hello.cc) uses `__STDC_HOSTED__`
to build in both modes.
Keep C linkage for callbacks that cross the ABI. Classes, templates and
automatic destructors work within the freestanding subset. This route has no
standard library or C++ runtime; [hosted C++20](hosted-cpp.md) has both. Avoid
features that require extra runtime symbols, including throwing exceptions,
RTTI, global destructors, guarded local statics and ordinary `new`/`delete`.
Check undefined references with `llvm-nm -u hello.o` before transferring it.
