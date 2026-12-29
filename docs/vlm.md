# Using the resident model

[Declarations and status codes](../include/kore/vlm.h) · [One turn](../examples/ask.c) · [Streaming](../examples/stream.c)

Call from the main thread. The launcher must be able to lend `infer-attach`.
The program needs enough memory and a filesystem view that can read the
resident model's descriptor and tokenizer. A matching model must be running.
The API lets a program use the current model. It gives no control over
model selection or service startup.

```sh
+heap zig cc -O2 -Iinclude examples/ask.c -o ask
sys::exec.ctl install ask +infer-attach +engine-memory
ask "Name a mammal that lays eggs."
+heap zig cc -O2 -Iinclude examples/stream.c -o stream
sys::exec.ctl install stream +infer-attach +engine-memory
stream "Pick a planet." "How long is its year?"
```

The memory grant allows additional backing when the launch heap is too
small. Installation and actual lending depend on the system. Check the
[availability table](availability.md) if a symbol is missing.

## One answer

Pass a null window to `kore_vlm_once` for automatic open and close, or reuse
an existing `KoreVlm` for independent calls. The prompt must be NUL-terminated
UTF-8. Keep inputs valid and the output writable and disjoint throughout the
call. Give the answer buffer room for its terminator. `TRUNCATED` leaves a
terminated UTF-8 prefix. A larger buffer or streaming avoids losing the tail.
A second call starts another generation.

Every `deadline_ns` is an **absolute** nanosecond reading in the
`kore_time_uptime` domain. Zero allows an unbounded wait. Check the clock
result and addition for overflow. The examples use a single deadline for
all waits in one invocation.

## A conversation

1. Open a window. On success open a session with an optional system message.
   `max_tokens` bounds the whole context. Zero uses the available limit.
2. Send a prompt with an optional image. `reply_tokens` bounds generation
   for this turn. Zero uses the remaining context. Only one turn may run
   per session.
3. Read events with `kore_vlm_session_next_event`. On `OPENED`, save the
   part number and kind. Route `TEXT` by part number. Consume text and
   argument spans **before the next call on this session** using their
   lengths. They have no guaranteed terminator. `CLOSED` ends one block.
   Tool calls are reports. Do not execute them as commands.
4. `ENDED` ends the turn. Inspect `finish` and `usage`. A token limit,
   exhausted context and cancellation differ from a normal stop.
   Earlier progress and statistics events carry counts and microsecond
   timings. Send a follow-up in the same session to retain context.
5. Close the session even on errors. This cancels outstanding generation
   and consumes the session even if the close times out. Close the window
   after every session has closed. A busy window is still owned.

For a picture, set `vision` when opening the session. Supply at most one
decoded `KoreVlmImage` per turn. Use packed RGB bytes, three per pixel,
without row padding. Check dimension multiplication for overflow before
allocation. `rgb_len` must match the full byte count. Keep the bytes alive
through the call. One-shot inference selects vision when passed an image.

## Diagnosing refusals

Read `kore_vlm_last_error` before another operation can overwrite the
diagnostic. Use the status code even when the message is empty.

| Status suffix | What to check |
| --- | --- |
| `UNAVAILABLE`, `NO_CODEC`, `NO_MODEL` | Main thread, actual launch grant, readable model files and a compatible resident model |
| `NO_VISION`, `IMAGE` | Session mode, model support, dimensions and byte count |
| `TOO_LONG`, `MEMORY` | Context space for input and reply, launch memory and picture size |
| `BUSY`, `IDLE` | Outstanding turn, unread events and open sessions |
| `TIMED_OUT`, `DEPARTED` | End the affected session. After departure release the window and open a fresh one when service resumes. |
