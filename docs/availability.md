# Availability and interface policy

This is a source SDK for Kore C programs. See [SDK versions](releases.md).
`KORE_ABI_VERSION` describes the core ABI in [kore.h](../include/kore.h).
Version 2 uses an 88-byte directory entry. Rebuild version 1 consumers.
That version alone says nothing about which optional libraries are installed.

| Interface | What the system must provide |
| --- | --- |
| C library, core, program and thread APIs | Use [`zig cc`](toolchain.md) with its embedded startup files and C library, or TCC with the system equivalents. Both require a compatible Libkore runtime. |
| [Clock readings and thread deadlines](api.md) | Check with `--deadlines` for `time`, `clock_gettime`, `kore_thread_identity`, `kore_thread_handle_identity` and `kore_thread_cond_wait_until`. See [deadline.c](../examples/deadline.c). Older runtimes lack these exports. |
| [Native Zig](toolchain.md) | Require the program allocation and guarded stack pair with `--native`. Earlier C programs can still use the base runtime. |
| [File descriptors and directory streams](files.md) | Kore's openat runtime. Plain `open` has been removed. The `+dagfs::` examples also need shell path lending. |
| [Environment variables](environment.md) | A runtime with all three `getenvat` exports. Check with `--environment`. Plain `getenv` does not exist. |
| [Dynamic libraries](libraries.md) | A loader-enabled runtime with all four exports. Check with `--loader`. |
| [Spawn and wait](posix.md) | A runtime with the spawn exports **and** a shell supporting `lend`. Older images may lack it. |
| [Windows](../include/kore/window.h) | libkore with the window exports, and `+window` at launch. Check with `--window`, which also asks for `kore_window_wake`: the first runtimes with windows lack it. |
| The desktop: more of [windows](../include/kore/window.h), and [files](../include/kore/files.h), [terminal](../include/kore/terminal.h), [machine](../include/kore/machine.h), [power](../include/kore/power.h) and [Wi-Fi](../include/kore/wifi.h) | The libkore of a matching Kore image. Check with `--desktop`. Kore answers with a refusal where the program was not given the right. |
| [VLM](vlm.md) | libkore with the VLM exports, model access and a launcher able to lend inference access. Use the SDK include path even on systems that omit the VLM header. |
| HTTP and TLS | HTTP is in the base runtime. HTTPS and direct [TLS calls](../include/kore/tls.h) need a TLS-enabled libkore build and caller-supplied trust roots. |
| [PCI names](../include/kore/pci_names.h) | Link `-lpci_names` on a system with the PCI name database. |
| [GPU, shared arena and discovery](devices.md), [parallel work and math](compute.md), pthread synchronization | Check for the complete extension with `--compute`. Earlier images can still use the original NPU and joined dispatch calls. |
| [Device APIs](devices.md) | The matching device and launch permissions. VIO requires `virtual-device`. The two VIO headers define the wire formats. |
| [Audio endpoints](../include/kore/audio.h) | Check all nine endpoint exports with `--audio`. Attaching a window also requires audio backend authority. |

A missing header is a compile-time problem. An unresolved symbol means the
link inputs do not supply that API. A refusal after launch can mean the
capability, resource or service is unavailable. Check these separately.

## What belongs in this kit

Use the [index](api.md) as the list of supported C entry points. Dynamic
loading ends at the public [dlfcn.h](../include/dlfcn.h) calls and their
opaque handles. Startup, loader internals, runtime hooks, service protocols,
hardware drivers and kernel interfaces stay outside this contract.
Finding a symbol with `dlsym` does not make it a public API. Reserved
identifiers such as the accessor behind `errno` are for header use.

Handles are opaque unless the application needs a value layout, such as a
completion record, a tensor binding or a virtual register page. Treat reserved
storage as private. A handle copy conveys no additional ownership. Embedders
may provide [additional contexts](core.md) that a standalone program cannot
construct.

## Tested baseline

The initial SDK targets the C interfaces tested together on the Kore 0.40.0
desktop build with core ABI 2. Check the actual runtime with
`python3 tests/check.py --library path/to/libkore.so --compute --loader`.
Add `--tls` for a TLS-enabled runtime. Loader and compute support coexist in
this build. Other images can provide different optional interfaces.

The x86-64 virtual machine ran the examples with the standard and TLS
runtimes. GPU and NPU discovery reported no matching devices. The inference
examples reported an unsupported model. TLS checks reached ClientHello
generation. AArch64 and RV64GC coverage was compilation and linkage only.

## Interface sources

The core, program, accelerator, math, threading, inference and TLS declarations
follow Libkore's C interfaces. File, socket, process and standard library
headers follow Kore's system C headers. The PCI name interface and virtual
accelerator layout follow their respective Kore providers.

The SDK gives spawn objects aligned opaque storage, adds the error names
returned by the runtime and provides a standard pthread include spelling.
The allocation alias header includes the standard declarations first to keep
include order safe.
It supplies the compiler type and varargs headers needed by the SDK itself.
The C11 atomics header uses Clang intrinsics or the compiler-provided header.
The compiler-specific `alloca` helper is outside the SDK.

For updates, review the public declarations and documentation together.
Compare parameter types, sizes, alignments, constants, lifetimes and error
semantics with the supplying release. Update the baseline and the index, run
the [checks](../tests/check.py) against each target library and exercise the
examples on a matching image. Keep implementations, private headers, binaries
and build paths out of the package.
