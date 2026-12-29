# Native projects with Spica

Attach the SDK's [SKILL.md](../SKILL.md) to `/skill install` in Spica.
Review the text, approve it and inspect `/skill kore-sdk`. You can also
paste the complete file on the next line after `/skill install`.
Keep the built-in `c-program` for quick checks against the system image.
Use `/skill kore-sdk` explicitly for an SDK project.

Give the assistant a view containing the SDK and your writable project,
for example two folders named `sdk` and `demo`. The skill carries no
filesystem or program grants. Ask it to read only the relevant headers,
examples and guides. For a first test try

```text
/skill kore-sdk Inspect sdk/examples/split. Explain the loader checks and propose a build with zig cc and LLD. Wait for approval before installing anything.
/skill kore-sdk Test my demo with a missing symbol. Keep main.c and probe.c separate. Show the Zig build and expected exit status.
```

## Build the export probe

The [entry point](../examples/split/main.c) handles arguments and output.
The [interface](../examples/split/probe.h) isolates the
[loader calls](../examples/split/probe.c). A null library name selects
the running program. Looking up an address never requires guessing a
function signature. For an example of calling a known export, see
[lookup.c](../examples/lookup.c) and [library loading](libraries.md).

### Compile and link with Zig

Use a writable copy of the devkit with the [Kore toolchain](toolchain.md).
Check that output and installed command names are free. From the devkit
root, enter the example directory and compile each source separately.

```text
cd examples/split
+heap zig cc -O2 -march=x86-64-v3 -c main.c -o main.o
+heap zig cc -O2 -march=x86-64-v3 -c probe.c -o probe.o
+heap zig ld.lld main.o probe.o -o zprobe
```

After a successful link, install the program and try both lookups.
The last command deliberately requests a missing symbol.

```text
sys::exec.ctl install zprobe
zprobe
zprobe no_such_function
```

### Reuse the same flags with response files

If your driver supports response files for C and LLD, replace the three
build commands inside `examples/split` with the following lines. Read
[flags.rsp](../examples/split/flags.rsp) and
[link.rsp](../examples/split/link.rsp) first.

```text
+heap zig cc @flags.rsp -o main.o main.c
+heap zig cc @flags.rsp -o probe.o probe.c
+heap zig ld.lld @link.rsp
```

The newer C, C++ and LLD drivers accept whitespace-separated words,
quotes, backslash escapes and nested `@file` arguments. Paths always
start at the launch folder. The limits are 16 levels, 256 files,
1 MiB of response data and 16,384 expanded arguments per invocation.
Rebuild both objects after editing `probe.h`. When only one source file
changes, recompile that file and relink. Stop on failure to avoid
installing a stale program.

### TCC fallback for C

For a lighter build or an image without Zig, start at the devkit root
and inspect [tcc.rsp](../examples/split/tcc.rsp).

```text
cd examples/split
tcc @tcc.rsp
sys::exec.ctl install tprobe
tprobe
tprobe no_such_function
```

The build command expands to `tcc main.c probe.c -o tprobe`.
Use `tcc -h` or `tcc -hh` for compiler options.

## Check the result

With either compiler the first run should print `Found kore_time_uptime`
and exit zero. The second should report a missing symbol and exit one.
Passing two arguments should exit two. The tests need no accelerator,
network or extra library. If the first lookup fails, check the actual
runtime exports and [availability](availability.md) before changing code.

## Working with Pip

Pip's `cc` shortcut runs TCC on one source file. For Zig builds, have
Pip prepare the commands. Type lines that request `+heap` in your own
Kore console. Share the output so Pip can verify each step. If a trusted
compiler already has the `engine-memory` grant, Pip can propose a build
without the `+heap` prefix. Keep the existing grants unchanged.

For commands that need no console-only grants, a reviewed
`request_user_command` starts a fresh terminal at home. Include the
working directory in each request. Keep arguments public and output
short. A Play block keeps its output private. If a result is incomplete,
check for an existing output or installation before retrying. A loader
error, a refused capability and a compiler diagnostic need different fixes.
