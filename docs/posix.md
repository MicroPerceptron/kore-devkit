# C library and POSIX subset

Use the [header index](api.md) for the complete function list. Kore supplies
a subset of familiar interfaces. Calls operate within the resources your
launcher supplied. An include or a successful link grants no authority.

## Spawn a child

On a [spawn-capable image](availability.md), try both commands below after
installing [run-child](../examples/spawn.c).

```sh
+heap zig cc -O2 -Iinclude examples/spawn.c -o run-child
sys::exec.ctl install run-child
run-child wc README.md
lend wc -- run-child wc README.md
```

The first invocation should report `ENOENT`. The second lends the program
permission to launch `wc` and returns the child's exit code. The shell must
itself be able to lend that command. Use a foreground command without
redirection or a pipe.

- [spawn.h](../include/spawn.h) functions return zero or an error number
  directly. Check that number. Both spawn variants match a lent executable
  name. There is no filesystem lookup or PATH search. Supply a null-terminated
  argument vector including the child's name. The environment is not forwarded.
  A child reads variables from [a directory it was lent](environment.md).
  An oversized command returns `E2BIG`.
- Spawn from main. Reap the current child before starting another
  (`EAGAIN`). A process ID belongs to the parent that received it.
- Pass null for default file actions and attributes. Otherwise call the
  matching init and destroy functions. The child receives relayed standard
  output and error. File actions can close these or duplicate one onto
  the other. No extra descriptors are inherited. At most 16 actions fit.
  An `addopen` can be recorded but fails at launch. Process groups,
  sessions and scheduling changes return `ENOTSUP`. Mask and default
  attributes convey no signal delivery.
- [wait](../include/sys/wait.h) and `waitpid` return the reaped PID or
  −1 with `errno` set. Use −1 as the requested PID for any child.
  `WNOHANG` can return 0 while a child still runs. Read status only after
  a positive return. Use `WIFEXITED` before `WEXITSTATUS` (low eight bits).
  External termination reports `WIFSIGNALED` and signal number 9.
  Waiting off main or without a matching child reports `ECHILD`.

## Descriptors and memory

[stdio.h](../include/stdio.h) provides output to `stdout` and `stderr`.
Descriptors 1 and 2 write to the same streams. There is no standard input
or `fopen`. Use [openat and directory streams](files.md) for files,
or run a [filesystem session](core.md) from main.

For a launch-held capability, [openat](../include/fcntl.h) takes
`KORE_AT_HELD`, a capability name and one access mode
(`O_RDONLY`, `O_WRONLY` or `O_RDWR`). Unknown names yield `ENOENT`,
missing capabilities `ENXIO` and insufficient access `EACCES`.
Use `kore_fd_describe` on memory and device descriptors. Check the return
before using `kind`, `access` and `length`. Close each descriptor once.

```c
#include <fcntl.h>
#include <kore/program.h>
#include <sys/mman.h>
#include <unistd.h>

int use_memory(void)
{
    int fd = openat(KORE_AT_HELD, "memory", O_RDWR);
    if (fd < 0)
        return -1;
    size_t length = 4096;
    void *p = mmap(NULL, length, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0);
    int closed = close(fd);
    if (p == MAP_FAILED)
        return -1;
    /* The mapping survives close. Work inside the requested length. */
    int unmapped = munmap(p, length);
    return closed || unmapped ? -1 : 0;
}
```

[Memory mappings](../include/sys/mman.h) draw from the same supply as the
heap. Use offset zero for ordinary memory and the original address and
length for unmap. The system chooses the address. Memory is initially
zeroed and readable, optionally writable. Fixed addresses, anonymous maps
and executable mappings are unavailable. Reuse lengths to conserve backing.
An unconfirmed unmap can return `EAGAIN`. A descriptor without a mapping
operation returns `ENODEV`. [Virtual devices](devices.md) have distinct
offsets and lifetimes.

[poll](../include/poll.h) reports readiness per descriptor. Check
`POLLNVAL` and `POLLERR`. Timeout units are milliseconds, zero probes
immediately and a negative timeout asks for an indefinite wait. Use this
to wait for a virtual device interrupt. Avoid unbounded waits when nothing
can wake the call. Use the socket timeouts below for network transfers.

## IPv4 clients and HTTP

Make socket and resolver calls from main. For a network client, request the network and memory grants when installing,
for example `sys::exec.ctl install fetch +network +engine-memory`.
The installation authority decides which grants are available.

1. Resolve a host and decimal port with [getaddrinfo](../include/netdb.h).
   Check its own error code with `gai_strerror`. Address results belong to
   the list until `freeaddrinfo`. For numeric addresses use
   [network byte order](../include/arpa/inet.h).
2. Use a blocking [IPv4 socket](../include/sys/socket.h), TCP stream or
   connected UDP datagram. Set `SO_RCVTIMEO` and `SO_SNDTIMEO` at
   `SOL_SOCKET` with a [timeval](../include/sys/time.h) in seconds and
   microseconds. A zero interval removes the bound. Expiry returns `EAGAIN`.
3. Connect, then use `send` and `recv` with zero flags or `write` and
   `read`. Advance a stream by the returned count. Zero on a nonempty
   stream receive indicates EOF. Preserve datagram boundaries. Close on
   every exit path. Listening and accepting connections are outside this API.

For HTTP, use [kore/program.h](../include/kore/program.h) on main. Create a
request with an explicit URL scheme, set headers, redirect limit and timeout,
then send. The timeout applies per connect, read and write. Check both the
library result and the HTTP status. Read until a successful zero-byte result.
Header values and the final URL are borrowed byte spans valid until response
free. Release both handles independently. HTTPS needs a TLS build and PEM
roots supplied with `kore_http_request_roots`.

Direct [TLS](../include/kore/tls.h) clients own their transport. Supply the
host and trust anchors, keep buffers disjoint and honor `consumed` after
each step. Send all ciphertext before advancing. Retry pending plaintext
until the write is acknowledged. Transport EOF alone does not authenticate
peer closure. Free the client on failure or completion.

## Threads

[pthread.h](../include/pthread.h) uses the [Kore lifecycle aliases](../include/kore/pthread.h).
Pass null attributes, check the returned error number and join or detach
exactly once. Keep the argument live through its last use. Use thread keys
for per-thread values. The main thread can use keys, but only managed workers
run key destructors on exit. Pair cleanup push and pop in the same lexical scope.
Cancellation is deferred. A request is not a join. Asynchronous cancellation
and custom stacks are outside this subset.

Use default (null) attributes and stable, process-private storage. Initialize
each object once, either with its initializer or with its init function.
Destroy only after every user has left. Return values are error numbers.
See [threads.c](../examples/threads.c) for a mutex shared with a worker.

With the x86-64 Kore TCC runtime that provides emulated TLS, you can also
use `_Thread_local` on complete C objects. Each thread starts with its own
copy of the initializer. Keep pointers to a worker's instance within that
worker's lifetime. [thread-local.c](../examples/thread-local.c) checks
isolation, block-scope state and explicit scalar `__atomic_*_n` operations.
The compiler supplies these builtins and the TLS resolver at link time.
They add no shared-library exports.

| Object | Usage |
| --- | --- |
| Mutex | `PTHREAD_MUTEX_INITIALIZER` creates a nonrecursive mutex. Only its owner may unlock. A failed try-lock returns `EBUSY`. |
| Condition | `PTHREAD_COND_INITIALIZER` starts idle. Hold the mutex, test the predicate in a loop and call `pthread_cond_wait` while false. Change the predicate under that mutex and signal or broadcast. Spurious wakes are possible. |
| Reader/writer lock | `PTHREAD_RWLOCK_INITIALIZER` allows multiple readers or one writer. Readers can delay a writer. Release before switching modes. |
| Barrier | Initialize with a nonzero count. Use exactly that many participants each phase. One successful caller gets `PTHREAD_BARRIER_SERIAL_THREAD`, the others get zero. |

Locks and barriers are not cancellation points. A managed condition wait
reacquires the mutex before cancellation cleanup. Install an unlock handler
before waiting. Use these calls on threads that can park. The pthread aliases
omit timed waits, custom attributes and process sharing.

For a bounded wait use `kore_thread_cond_wait_until` with an **absolute**
`CLOCK_MONOTONIC` deadline in nanoseconds. It returns with the mutex held
even on `KORE_THREAD_ETIMEDOUT`. Recheck the predicate after waking.
Compare `kore_thread_identity()` with `kore_thread_handle_identity(worker)`
while the handle is live. An identity grants no control over the thread.
See [deadline.c](../examples/deadline.c).

See [parallel work](compute.md) and [futex rules](core.md).
