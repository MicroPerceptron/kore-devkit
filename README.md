# Kore Devkit

Build native programs on Kore with `zig cc` for C, `zig c++` for C++20,
and [Zig](docs/zig.md) for direct access to the Kore API. This source kit
includes [headers](docs/api.md), Zig bindings, examples, offline guides
and a [Spica skill](SKILL.md).

**SDK 0.1.0 · Core ABI 2** · [Compatibility](docs/availability.md) · [Changes](CHANGELOG.md)

Browse the [developer portal][portal] for searchable guides, examples and source downloads.

[portal]: https://microperceptron.github.io/kore-devkit/

## Run your first program

Use a writable copy of the devkit on x86-64-v3 Kore. The
[Kore build of Zig](docs/toolchain.md) is supplied separately.
Check `zig version` and `zig help` in a Kore terminal.

From the devkit root, review and compile [hello.c](examples/hello.c).
After a successful build, install the program under an unused name and run it.

```sh
+heap zig cc -O2 -Iinclude examples/hello.c -o hello-sdk
sys::exec.ctl install hello-sdk
hello-sdk
```

Expect `Hello from Kore,` followed by the seconds since boot. The
`+heap` prefix lends memory for this invocation. The `-Iinclude` flag
selects the devkit headers. After editing the source, rebuild and reinstall
the program to run your changes.

If Zig is unavailable or memory is tight, TCC can build this C example.
Use `tcc -Iinclude examples/hello.c -o hello-sdk` for the first line,
then install and run as above.

For C++, try [hello.cc](examples/hello.cc) in the same directory.

```sh
+heap zig c++ -O2 -Iinclude examples/hello.cc -o hello-cpp
sys::exec.ctl install hello-cpp
hello-cpp
```

The C++ example also prints the SDK version. Next, [build two C files
and link them with LLD](docs/spica.md) or [run the Zig SPMD example](docs/zig.md).

## Explore by task

| Task | Guide | Example |
| --- | --- | --- |
| Call the C API from Zig | [Zig modules and allocators](docs/zig.md) | [SPMD and device buffers](examples/sdk.zig) |
| Write C++ | [Hosted C++20](docs/hosted-cpp.md) or [freestanding C++17](docs/cpp.md) | [Uptime](examples/hello.cc) or [worker thread](examples/native.cc) |
| Work with files | [Launch directories](docs/files.md) and [core APIs](docs/core.md) | [List a directory](examples/list.c) |
| Pass data to another program | [Environment](docs/environment.md) and [spawn](docs/posix.md) | [Environment access](examples/env.c) or [launch a child](examples/spawn.c) |
| Load a library | [Dynamic loading](docs/libraries.md) | [Resolve an export](examples/lookup.c) |
| Run parallel code | [Threads](docs/posix.md) and [SPMD](docs/compute.md) | [Counter](examples/threads.c), [reduction](examples/parallel.c) or [resident workers](examples/resident.c) |
| Use the resident model | [Inference](docs/vlm.md) | [Ask](examples/ask.c) or [stream](examples/stream.c) |
| Use GPU, NPU or Accel | [Devices and memory](docs/devices.md) | [Discover](examples/accelerators.c) or [copy](examples/device-copy.c) |
| Drive a virtual device | [VIO queues and audio](docs/devices.md) | [Sound loopback](examples/vio-sound.c) |

A declaration tells you how to call an API. Check [runtime availability](docs/availability.md),
the resources lent to the program and the returned status before using a result.
The public loader interface ends at [dlfcn.h](include/dlfcn.h) and opaque handles.

## Use Spica

Attach [SKILL.md](SKILL.md) to `/skill install` in Spica, review the guide
and approve it. You can also fetch the file directly on Kore.

```sh
fetch -f -o SKILL.md https://raw.githubusercontent.com/MicroPerceptron/kore-devkit/main/SKILL.md
```

Give Spica a view containing the devkit and your project. Try
`/skill kore-sdk Explain examples/split and propose a build with zig cc and LLD`.
The [walkthrough](docs/spica.md) explains permissions and verification.

## Verify on a development host

Use Python 3.9+ and Clang for the C and C++ checks. The Zig checks also
need Zig 0.16.0 and `llvm-nm` or a multi-target `nm`.

```sh
python3 tests/check.py
python3 tests/check_zig.py
```

These checks cover x86-64, AArch64 and RV64GC layouts and compilation.
Run the examples on Kore to check execution. If you have a matching
runtime, use `python3 tests/check.py --library path/to/libkore.so --loader --compute`
to check its exports. See [versioning and packaging](docs/releases.md)
to build a source ZIP.

To update the bindings after editing headers in a Git checkout,
run `python3 tools/zig_bindings.py`. Review both generated modules
and run the checks again. Keep the API index and the source archive
manifest in sync with public files.

## Licensing

- [MPL-2.0](LICENSE) covers the headers, Zig bindings, tests and tools.
- [MIT](LICENSE-MIT) covers the examples, guides, README, changelog and
  Spica skill. Keep the MIT notice with copies or substantial portions.
