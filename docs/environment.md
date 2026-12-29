# Environment variables

Kore has no environment block, so `getenv`, `setenv`, `unsetenv`, `putenv`
and `environ` do not exist. POSIX offers no directory-relative form of them.
Kore adds three calls in [stdlib.h](../include/stdlib.h) shaped like
[openat](files.md). An environment is a directory you hold. A variable is a
file in it. The file name is the variable name and the file bytes are the
value. `KORE_AT_ENV` names the directory your launch was lent as `env`.

Check [availability](availability.md) with `--environment` first.

## Get, set and unset

Build [env.c](../examples/env.c) from the SDK directory.

```sh
+heap zig cc -O2 -Iinclude examples/env.c -o env-sdk
sys::exec.ctl install env-sdk
mkdir settings
env-sdk settings EDITOR vi
env-sdk settings EDITOR
env-sdk settings -u EDITOR
```

The second command prints `vi`. The shell can make the same variable with
`touch settings/EDITOR` and `write settings/EDITOR vi`. The shell's `write`
adds no newline. A file written another way keeps every byte its writer put
there, including a trailing newline.

```c
int env = openat(AT_FDCWD, "settings", O_RDONLY | O_DIRECTORY);
char editor[64];
ssize_t length = getenvat(env, "EDITOR", editor, sizeof editor);
if (length >= 0 && (size_t)length < sizeof editor)
    puts(editor);
```

| Call | Result |
| --- | --- |
| `getenvat(envfd, name, value, size)` | The whole length of the value without its terminator, or −1. Writes a terminated copy cut to `size`. A result of at least `size` means the value did not fit. Pass size zero to ask the length. |
| `setenvat(envfd, name, value, overwrite)` | Zero or −1. With `overwrite` zero, an existing variable keeps its value and the call succeeds. |
| `unsetenvat(envfd, name)` | Zero or −1. Removing a variable that is not set succeeds. |

- `envfd` is `KORE_AT_ENV` or a directory descriptor from `openat`.
  `AT_FDCWD` is refused with `ENOTDIR`.
- A name is one directory entry of at most 78 bytes without `=` or `/`.
  Other names return `EINVAL` or `ENAMETOOLONG`. A missing variable returns
  `ENOENT`. A name that belongs to a subdirectory returns `EISDIR`.
- Each call reads the directory as it is. Nothing is cached and no pointer
  into shared storage is returned. Any thread may call.
- A value that another program replaces during a read is read again, up to
  three more times. After that `getenvat` returns `EAGAIN`.
- A replacement happens in one step. Another reader sees the old value or
  the new one. The change is durable when the call returns. `EAGAIN` means
  the call could not stage the value. Call again.
- List variables with [fdopendir](files.md). Skip entries whose name
  contains `=`. Those are values being staged.

## Lend an environment

`KORE_AT_ENV` is the directory the launch lent under the name `env`. A lend
takes the last name of its path, so lend a directory called `env`. On a
shell with path lending, lend it for one launch.

```sh
mkdir settings
mkdir settings/env
touch settings/env/EDITOR
write settings/env/EDITOR vi
+dagfs::settings/env::r env-sdk EDITOR
```

The last command prints `vi`. The shell refuses the lend when the directory
you launch from already holds something named `env`.

```c
char editor[64];
ssize_t length = getenvat(KORE_AT_ENV, "EDITOR", editor, sizeof editor);
```

- Only the lend answers. A directory named `env` beside the program is not
  the environment, because anyone who can write there could have made it.
  Do not write `openat(AT_FDCWD, "env", ...)` to find the environment. That
  path reaches such a directory first.
- With no `env` lent, the calls return `ENOENT`. With a file lent as `env`,
  they return `ENOTDIR`.
- Rights follow the lend. A directory lent with `::r` can be read but not
  changed, and `setenvat` and `unsetenvat` return `EACCES`.
- `openat(KORE_AT_ENV, ".", O_RDONLY | O_DIRECTORY)` opens the lent
  directory as a descriptor. Use it to list variables or to make many calls
  without entering the lend each time. No other path resolves from
  `KORE_AT_ENV`.

Nothing is inherited. A [spawned child](posix.md) receives no variables
unless its own launch lends it a directory. Two programs lent the same
directory share its variables. Make a private directory for a private set
and pass its descriptor.

## Port code that calls getenv

Read the lent environment and keep storage for the answer. The runtime
exports no `getenv`.

```c
#include <stdlib.h>

static const char *port_getenv(const char *name)
{
    static char value[1024];
    ssize_t length = getenvat(KORE_AT_ENV, name, value, sizeof value);
    return length >= 0 && (size_t)length < sizeof value ? value : NULL;
}
```

The result stays valid until the next call, so use it from one thread at a
time or give each caller its own buffer. A value longer than the buffer is
treated as not set.
The [hosted C++ library](hosted-cpp.md) keeps its own `getenv` returning
null.
