# Files and directory descriptors

Use [openat](../include/fcntl.h) for ordinary file I/O. For a callback-based
session with graph operations, see [core APIs](core.md). A POSIX file
descriptor and a `KoreFsHandle` belong to different APIs.

## List a directory

Build [list.c](../examples/list.c) from the SDK directory.

```sh
+heap zig cc -O2 -Iinclude examples/list.c -o list-sdk
sys::exec.ctl install list-sdk
list-sdk docs
```

Each line gives the size in bytes and the name. A trailing slash marks a
directory. With no argument the program lists its launch directory.

## Choose the starting point

| First argument | How the name is resolved |
| --- | --- |
| `AT_FDCWD` | Within the launch view, including named grants. Use `"."` for the root itself. |
| A directory descriptor | Beneath the directory you opened with `O_RDONLY \| O_DIRECTORY`. Each operation needs sufficient rights along that route. |
| `KORE_AT_HELD` | Only for `openat` on a [held capability](posix.md). Use `"memory"`, `"device/virtual/accel"` or `"device/virtual/sound"` with an access mode alone. |

The runtime removed plain `open`. Replace `open("/kore/memory", O_RDWR)`
with `openat(KORE_AT_HELD, "memory", O_RDWR)`. Include
[kore/program.h](../include/kore/program.h) for the selector. For an
ordinary file, use `openat(AT_FDCWD, "data.txt", O_RDONLY)`.

An absolute path or a `..` component returns `EXDEV`. The resolver skips
`.` and repeated slashes within a path. A trailing slash requires a directory.
Use UTF-8 names of at most 78 bytes, up to 32 names and 4096 path bytes.
An empty path normally fails with `ENOENT`. For `fstatat` on the descriptor
itself, use `""` with `AT_EMPTY_PATH`.

### Lend another path at launch

On a shell with path lending, the shell can resolve a path outside the
program's launch directory and expose it by its last component. For example,
if the terminal can share a sibling directory named `samples`, run

```sh
+dagfs::../samples::r list-sdk samples
```

The program sees `samples` for this launch. The `..` is consumed by the
shell. The program still cannot climb out of its own directory. Use a free
name in the launch directory. A collision refuses the launch. The shell
accepts up to eight paths, separated by commas without spaces. Explicit
`::r` restricts the lend to reading. Lends end when the launch is reaped.

## Read, write and close

[unistd.h](../include/unistd.h) declares the descriptor calls.
Any thread can use a file descriptor. Threads share its position.
Use `pread` and `pwrite` for explicit offsets without moving it. Ordinary
`write` with `O_APPEND` writes at the end. For regular files, `lseek` uses
`SEEK_SET`, `SEEK_CUR` or `SEEK_END`. A directory accepts only a rewind to
zero. Close a descriptor after its last user finishes.

```c
#include <fcntl.h>
#include <unistd.h>

int append_line(int dir)
{
    static const char line[] = "ready\n";
    int fd = openat(dir, "events", O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0)
        return -1;
    ssize_t written = write(fd, line, sizeof line - 1);
    int closed = close(fd);
    return written == (ssize_t)(sizeof line - 1) && !closed ? 0 : -1;
}
```

Check the count after every transfer. A short write can leave a prefix in
the file. Never replay that prefix. Zero from a nonempty read means EOF.
Writes are durable on success. `fsync` and `fdatasync` are accepted.
`ftruncate` changes a writable file's length and zero-fills extensions.
File-backed `mmap` is unavailable.

## Metadata and names

- [sys/stat.h](../include/sys/stat.h) and [sys/types.h](../include/sys/types.h)
  define the target layouts. Use `fstat` on an open descriptor or `fstatat`
  for a name. `st_ino` identifies the object, `st_nlink` counts names, and
  `st_mode` reflects the kind and route rights. Creation modes are ignored.
  `st_atim` repeats `st_mtim`. `futimens` and `utimensat` validate both times
  and retain only modification time. Use `UTIME_NOW` or `UTIME_OMIT` in
  `tv_nsec` to select the current time or leave a time unchanged.
- Use `mkdirat` for a directory. To create a file only if its name is free,
  use `O_CREAT | O_EXCL`. `O_TRUNC` needs write access. `O_CREAT | O_DIRECTORY`
  fails with `EINVAL`.
- [renameat](../include/stdio.h) moves a name and can replace an existing
  file. `linkat` adds another name. Both require the same grant at both
  ends. `unlinkat` removes a name. Pass `AT_REMOVEDIR` for an empty directory.
- `faccessat` checks existence with `F_OK` or rights with `R_OK`, `W_OK`
  and `X_OK`. Check the actual operation too. There are no symbolic links.
  `readlinkat` returns `EINVAL` for an existing object.
- Integer calls normally return −1 on failure and set [errno](../include/errno.h).
  Common failures include `EACCES` for insufficient rights, `ESTALE` after
  revocation and `ENXIO` when the launch lacks a filesystem.

## Directory streams

[fdopendir](../include/dirent.h) takes ownership only on success. After a
failure, close the original descriptor. After success, use `closedir` once.
`dirfd` borrows the descriptor. Use the stream from one thread at a time.

Clear `errno` immediately before each `readdir`. A null result with zero
`errno` means end of listing. Use or copy the entry before advancing.
The listing excludes `.` and `..`. Changes may appear between pages.
`rewinddir` starts a fresh pass.
