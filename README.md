# Kore Devkit

Build native C, C++ and Zig programs on Kore. The devkit contains the
[public API](docs/api.md), [Zig bindings](docs/zig.md), runnable examples,
offline guides and an optional [Spica skill](SKILL.md).

**SDK 0.1.0 · Core ABI 2** · [Compatibility](docs/availability.md) · [Changes](CHANGELOG.md)

## Run your first program

Put this directory on a Kore machine with TCC. In a terminal at the
devkit root, compile [hello.c](examples/hello.c), install the resulting
executable under an unused name and run it.

```sh
tcc -Iinclude examples/hello.c -o hello-sdk
sys::exec.ctl install hello-sdk
hello-sdk
```

Expect `Hello from Kore,` followed by the number of seconds since boot.
Installing a command changes what runs under that name. Review the source
before installing. For subsequent edits, rebuild and reinstall after a
successful compile.

If you have [Kore's Zig toolchain](docs/toolchain.md), you can replace
the first line with `+heap zig cc -Iinclude examples/hello.c -o hello-sdk`.
The compiler, runtime libraries and OS image are supplied separately.
The [two-file example](docs/spica.md) shows both compilers, response
files, and successful and failed symbol lookups.

## Explore by task

| Task | Guide | Example |
| --- | --- | --- |
| Call the C API from Zig | [Zig modules and allocators](docs/zig.md) | [SPMD and device buffers](examples/sdk.zig) |
| Write C++ | [Freestanding C++17](docs/cpp.md) or [hosted C++20](docs/hosted-cpp.md) | [Uptime](examples/hello.cc) or [worker thread](examples/native.cc) |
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
`/skill kore-sdk Explain examples/split and propose a TCC build`.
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
