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
/skill kore-sdk Inspect sdk/examples/split. Explain the loader checks and propose a TCC build. Wait for approval before installing anything.
/skill kore-sdk Add a probe for a missing symbol to my demo. Keep main.c and probe.c separate. Show the Zig build and expected exit status.
```

## Build the export probe

The [entry point](../examples/split/main.c) handles arguments and output.
The [interface](../examples/split/probe.h) isolates the
[loader calls](../examples/split/probe.c). A null library name selects
the running program. Looking up an address never requires guessing a
function signature. For an example of calling a known export, see
[lookup.c](../examples/lookup.c) and [library loading](libraries.md).

In a Kore terminal, start in the SDK directory on a writable copy.
Check that the output and installed command names are free. Change both
the response file and the commands if you need other names.

```text
cd examples/split
tcc -h
tcc @tcc.rsp
sys::exec.ctl install tprobe
tprobe
tprobe no_such_function
```

The [TCC arguments](../examples/split/tcc.rsp) are equivalent to
`tcc main.c probe.c -o tprobe`. Use `tcc -hh` for more options. TCC can
also compile with `-c` and link object files. Include paths such as
`-Iinclude` start at the program's launch folder. Put headers inside
that tree. Build from its root if several subdirectories share headers.

For Zig with C driver response support, stay in the same folder.
Inspect [flags.rsp](../examples/split/flags.rsp) and
[link.rsp](../examples/split/link.rsp) first. Type these lines in a
terminal where you can lend heap memory.

```text
+heap zig cc @flags.rsp -o main.o main.c
+heap zig cc @flags.rsp -o probe.o probe.c
+heap zig ld.lld @link.rsp
sys::exec.ctl install zprobe
zprobe
zprobe no_such_function
```

If the [compiler](toolchain.md) lacks C and LLD response files, spell out
the three build commands instead.

```text
+heap zig cc -O2 -march=x86-64-v3 -c main.c -o main.o
+heap zig cc -O2 -march=x86-64-v3 -c probe.c -o probe.o
+heap zig ld.lld main.o probe.o -o zprobe
```

The newer C, C++ and LLD drivers accept whitespace-separated words,
quotes, backslash escapes and nested `@file` arguments. Paths always
start at the launch folder. The limits are 16 levels, 256 files,
1 MiB of response data and 16,384 expanded arguments per invocation.
Rebuild both objects after editing probe.h. Recompile only the changed
source after editing one .c file, then relink and reinstall. Stop on
any failure to avoid running a stale binary.

## Check the result

With either compiler the first run should print `Found kore_time_uptime`
and exit zero. The second should report a missing symbol and exit one.
Passing two arguments should exit two. The tests need no accelerator,
network or extra library. If the first lookup fails, check the actual
runtime exports and [availability](availability.md) before changing code.

Pip's `cc` tool handles one C source. For a multi-file build a reviewed
`request_user_command` starts a fresh terminal at home. Include the
working directory in each request. Keep arguments public and output
short. A Play block keeps its output private. If a result is incomplete,
check for an existing output or installation before retrying. A loader
error, a refused capability and a compiler diagnostic need different fixes.
