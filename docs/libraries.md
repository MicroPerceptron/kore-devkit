# Load a library by directory

[Loader declarations](../include/dlfcn.h) · [File descriptors](../include/fcntl.h) · [Example](../examples/lookup.c)

Include `<dlfcn.h>` for the four loader calls, flags and `KORE_AT_LIBS`.
Kore links them through `libkore.so` without extra linker flags. Check
[runtime availability](availability.md) on older images.

```sh
+heap zig cc -O2 -Iinclude examples/lookup.c -o lookup-sdk
sys::exec.ctl install lookup-sdk
lookup-sdk
```

With no arguments the example opens the program's own scope, resolves
`kore_time_uptime` and calls it with the signature from [kore.h](../include/kore.h).
To check an export in a trusted installed library, pass its filename and
a symbol name as two arguments. On images with the Kore demo libraries,
try the following command.

```sh
lookup-sdk libdl_demo.so dl_demo_answer
```

The example prints `Found dl_demo_answer` without calling that function.
**Loading code can run constructors**, even for a lookup.

## Open and resolve

1. Give `dlopenat` a directory and one filename without slashes. Use
   `KORE_AT_LIBS` for system libraries, `AT_FDCWD` for the launch root or
   [open a directory](files.md) yourself. A null name selects the program.
   The object must be admitted as executable code. Naming a data file
   with a `.so` suffix grants no permission to execute it.
2. Choose exactly one of `RTLD_NOW` and `RTLD_LAZY`. Both resolve dependencies
   before returning. Dependencies are sought in the requested directory
   and then the system library directory. `RTLD_LOCAL` is the default.
   `RTLD_GLOBAL` lets libraries opened later bind to this library.
3. A successful open returns an opaque handle. `dlsym` searches that
   library and its dependencies. For program-wide lookup, `RTLD_DEFAULT`
   searches the program, its startup libraries and global modules.
   Clear any prior error with `dlerror()`, call `dlsym`, then read
   `dlerror()` once. Only call a function when its exact ABI is known.
4. Balance successful opens with `dlclose`. Zero means success. Never close
   `RTLD_DEFAULT`. After releasing the last reference, stop using the
   handle. The library stays mapped for the process lifetime, even without
   `RTLD_NODELETE`. Reopening can find the previous state.

Loader failures are reported through `dlerror` on the calling thread.
Each message can be retrieved once. Copy it before another loader failure
on that thread. Constructors run on the opening thread before return.
The last `dlclose` does not run destructors. At normal exit, the runtime
can skip finalizers if other threads remain, including the controller
created by starting a pthread. `_Exit` skips them. Finish required cleanup
explicitly before exit and avoid loader calls during teardown.

The current runtime admits up to eight late-loaded libraries of at most
256 KiB each. They cannot use thread-local storage. Plain `dlopen`, search
paths, `RTLD_NEXT` and `RTLD_NOLOAD` are outside this API.
