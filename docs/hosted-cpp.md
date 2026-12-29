# Hosted C++20 on Kore

Use a [native compiler](toolchain.md) with hosted libc++ support.
In a Kore terminal at the devkit root, build the
[threaded example](../examples/native.cc).

```sh
+heap zig c++ -O2 examples/native.cc -o native-cpp
sys::exec.ctl install native-cpp
native-cpp
```

Look for `native libc++ passed` and `native destructor passed`.
The example initializes a global vector, sorts it on a worker thread,
joins the worker and checks teardown. For a broader test build
[hosted.cc](../examples/hosted.cc) the same way under a different name.

Compile each translation unit with `zig c++ -c` and link the objects
with `zig ld.lld first.o second.o -lc++ -o demo` for larger projects.
The driver supplies startup code and links the C++ library statically.
The target machine provides the matching Libkore runtime.

## Portability

RTTI, threads and automatic destruction are supported. Exceptions are
disabled. Operations that would throw can terminate the program.
Use [directory descriptors](files.md) for file access. The hosted port
omits `std::filesystem`, file streams and wide-character I/O. The locale
is C and local time is UTC. Check the available thread and stack budgets
before running workloads with deep call chains.

For programs using just the C API, see [freestanding C++17](cpp.md).
