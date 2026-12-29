# Core application APIs

[Core declarations](../include/kore.h) · [Program declarations](../include/kore/program.h) · [Index](api.md)

Start in `main`. The ordinary C entry point receives a null-terminated argument
vector. Check `argc` before using any argument. The main stack is bounded by
`KORE_MAIN_STACK_BYTES`. Use the heap for large buffers.

For descriptor-based I/O from main or a worker, see
[openat and directory streams](files.md). Keep blocking host calls outside
filesystem callbacks. The callback already runs on the host thread.

## Read a file

```sh
+heap zig cc -O2 -Iinclude examples/prefix.c -o prefix
sys::exec.ctl install prefix
prefix README.md
```

[prefix.c](../examples/prefix.c) prints up to 256 bytes. It deliberately
requests one transfer. To read the whole file, advance by each confirmed
`count` and request the next chunk until EOF. The path is relative to the
launch's filesystem view. The empty path selects its root. Parent traversal
with `..` is refused.

1. Call `kore_fs_run` from main with a step function and your own state.
   The first completion is `KORE_OP_START`.
2. Submit one operation and return. `KORE_STATUS_QUEUED` means the request
   was accepted. Inspect the next completion's `status`, `error` and
   `provider_error` for its outcome. A rejected submission has no future
   completion.
3. On a successful read, use `kore_fs_read_data` before submitting again.
   On a list, use `kore_fs_entry` and follow `has_next` and `next_cursor`.
   Names have explicit lengths. Keep at most `KORE_FS_HANDLE_CAPACITY`
   views open. Transfers are bounded by `KORE_FS_BUFFER_CAPACITY`.
4. To finish, return without queuing anything. The session closes outstanding
   views. Check the run result as well as your operation result. A successful
   explicit close invalidates every copy of the handle.

The callback runs while main waits. Keep the context and completion local to
that call. Avoid blocking, stream output, waits on another thread and
`longjmp` inside it. Write buffers are copied at submission. Check for short
writes, resize explicitly when needed and request sync for persistence.
An indeterminate result gives no basis to repeat a mutation. Stop using a
quarantined session. Use `kore_dag_link` and `kore_dag_detach` for graph
edges. Compatibility unlink has different directory rules.

## Memory, collections and random values

Use [stdlib.h](../include/stdlib.h) for ordinary allocation. The optional
[kore/stdlib.h](../include/kore/stdlib.h) maps the four allocation names
to the Kore allocator. Pair each allocation with its own allocator and check
failure. `kore_memory_heap_budget` is a snapshot. Fragmentation and concurrent
allocations can change what fits.

`kore_hash_table_create_default` uses the process heap. A custom allocator
must honor size and alignment and outlive the table. Entries stay yours.
Keep keys and hashes stable while stored and do not reenter from callbacks.
`kore_random_fill` fills the entire destination on success and preserves it
on failure. `kore_random_range` excludes the upper bound.

## Time and parallel work

`kore_time_uptime` returns monotonic nanoseconds. `kore_time_wall` uses the
Unix epoch. Check the status before reading either. The sleep and yield
operations take a live callback context and follow the same queue rule as I/O.

`kore_thread_run` and `kore_spmd_dispatch` join before returning. Keep data
live, synchronize shared writes and use disjoint tile ranges. Call from a
thread that can block. For independent lifetimes use [threads](posix.md).
For futex waits, keep the aligned 32-bit word live at a stable address. Use
atomic operations throughout, publish the condition with a sequentially
consistent store before wake and recheck after every wake. Timeouts are
relative nanoseconds.

**Embedding only.** An embedding host can lend a `KoreRandom` for
`kore_random_fill_from` or a `KoreTaskBatch` for `kore_task_prepare`.
Preparation needs subsequent host admission. Keep callback data live until
a terminal poll, then release the record. Releasing a record does not
cancel work. Standalone programs use the owner-free random calls and the
thread APIs.
