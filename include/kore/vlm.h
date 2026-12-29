/* SPDX-License-Identifier: MPL-2.0 */
/* libkore.so: the loaded model for an independent C program, one level below a chat. Link with -lkore. */

#ifndef KORE_VLM_H
#define KORE_VLM_H

#pragma once

/* Declarations from libkore (cbindgen 0.29.4). See docs/availability.md. */

#include "../kore.h"

/**
 * `KoreVlmEvent.kind`: the turn left the queue and began.
 */
#define KORE_VLM_EVENT_STARTED 1

/**
 * `KoreVlmEvent.kind`: prefill progress, `done` positions of `total`.
 */
#define KORE_VLM_EVENT_PREFILL 2

/**
 * `KoreVlmEvent.kind`: block `part` opened, of `part_kind`; a call's
 * tool name is its `text`.
 */
#define KORE_VLM_EVENT_OPENED 3

/**
 * `KoreVlmEvent.kind`: more of block `part`'s text.
 */
#define KORE_VLM_EVENT_TEXT 4

/**
 * `KoreVlmEvent.kind`: block `part` closed.
 */
#define KORE_VLM_EVENT_CLOSED 5

/**
 * `KoreVlmEvent.kind`: block `part` was a complete tool call: its name
 * in `text`, its arguments in `arguments` (null when they did not read as
 * a call). No tools are declared through this API; it is reported only.
 */
#define KORE_VLM_EVENT_CALL 6

/**
 * `KoreVlmEvent.kind`: the turn's times, in `timing`.
 */
#define KORE_VLM_EVENT_STATS 7

/**
 * `KoreVlmEvent.kind`: the context is nearly full; `done` positions
 * are left.
 */
#define KORE_VLM_EVENT_CONTEXT_LOW 8

/**
 * `KoreVlmEvent.kind`: the turn ended, `finish` saying how, `usage`
 * what it took. The last event of a turn.
 */
#define KORE_VLM_EVENT_ENDED 9

/**
 * `KoreVlmEvent.part_kind`: the answer.
 */
#define KORE_VLM_PART_ANSWER 1

/**
 * `KoreVlmEvent.part_kind`: the model's reasoning.
 */
#define KORE_VLM_PART_REASONING 2

/**
 * `KoreVlmEvent.part_kind`: a tool call.
 */
#define KORE_VLM_PART_CALL 3

/**
 * `KoreVlmEvent.finish`: the model stopped on its own.
 */
#define KORE_VLM_FINISH_STOP 1

/**
 * `KoreVlmEvent.finish`: the reply's token bound ran out.
 */
#define KORE_VLM_FINISH_LENGTH 2

/**
 * `KoreVlmEvent.finish`: the session's context is full.
 */
#define KORE_VLM_FINISH_CONTEXT_FULL 3

/**
 * `KoreVlmEvent.finish`: the turn was cancelled (a session closed
 * under it, a deadline).
 */
#define KORE_VLM_FINISH_CANCELLED 5

/**
 * What a `kore_vlm_*` call answered.
 */
enum KoreVlmStatus
#if defined(__cplusplus) || __STDC_VERSION__ >= 202311L
  : uint32_t
#endif // defined(__cplusplus) || __STDC_VERSION__ >= 202311L
 {
  /**
   * Done.
   */
  KORE_VLM_STATUS_OK = 0,
  /**
   * A null handle or pointer, a string that is not UTF-8, or a value out
   * of range. Nothing changed.
   */
  KORE_VLM_STATUS_INVALID_ARGUMENT = 1,
  /**
   * No inference: the launch lent no attach send (the program's profile
   * lacks `infer-attach`), or the call was not made on the main thread
   * of a Kore program.
   */
  KORE_VLM_STATUS_UNAVAILABLE = 2,
  /**
   * The resident model's codec could not be read: no filesystem face, no
   * package descriptor, or no tokenizer table beside the model.
   */
  KORE_VLM_STATUS_NO_CODEC = 3,
  /**
   * The window's model table lists no model this codec speaks (none that
   * takes pictures, for a session that sends them).
   */
  KORE_VLM_STATUS_NO_MODEL = 4,
  /**
   * The session's model takes no pictures.
   */
  KORE_VLM_STATUS_NO_VISION = 5,
  /**
   * The picture's bytes disagree with its dimensions, or it is larger
   * than the model takes.
   */
  KORE_VLM_STATUS_IMAGE = 6,
  /**
   * The turn does not fit the session's context; nothing was sent.
   */
  KORE_VLM_STATUS_TOO_LONG = 7,
  /**
   * A turn is still running on the session, the submission channel is
   * full, or sessions are still open on the handle being closed.
   */
  KORE_VLM_STATUS_BUSY = 8,
  /**
   * No turn is running on the session: nothing more will be said.
   */
  KORE_VLM_STATUS_IDLE = 9,
  /**
   * Memory for the codec, the window or the reply ran out.
   */
  KORE_VLM_STATUS_MEMORY = 10,
  /**
   * The deadline passed first.
   */
  KORE_VLM_STATUS_TIMED_OUT = 11,
  /**
   * The backend stopped serving this window; close the handle and open
   * another.
   */
  KORE_VLM_STATUS_DEPARTED = 12,
  /**
   * The backend refused the request (`kore_vlm_last_error` says why).
   */
  KORE_VLM_STATUS_BACKEND = 13,
  /**
   * The codec could not render the turn or read the reply.
   */
  KORE_VLM_STATUS_CODEC = 14,
  /**
   * The answer was longer than the buffer: what fit was written,
   * NUL-terminated, cut at a character boundary.
   */
  KORE_VLM_STATUS_TRUNCATED = 15,
};
#ifndef __cplusplus
#if __STDC_VERSION__ >= 202311L
typedef enum KoreVlmStatus KoreVlmStatus;
#else
typedef uint32_t KoreVlmStatus;
#endif // __STDC_VERSION__ >= 202311L
#endif // __cplusplus

/**
 * A window on the resident backend, and the model's codec over it.
 */
typedef struct KoreVlm KoreVlm;

/**
 * A session on a window: turns that go on from each other.
 */
typedef struct KoreVlmSession KoreVlmSession;

/**
 * A decoded picture: packed 8-bit RGB rows, `width * height * 3` bytes.
 * The program decodes and sizes it; the backend never parses a container.
 */
typedef struct KoreVlmImage {
  uint32_t width;
  uint32_t height;
  const uint8_t *rgb;
  size_t rgb_len;
} KoreVlmImage;

/**
 * A turn's positions.
 */
typedef struct KoreVlmUsage {
  /**
   * Positions its prompt took.
   */
  uint32_t prompt;
  /**
   * Of those, positions reused from a cache.
   */
  uint32_t cached;
  /**
   * Ids it generated.
   */
  uint32_t generated;
  /**
   * Speculative ids accepted.
   */
  uint32_t accepted;
} KoreVlmUsage;

/**
 * A turn's times, in microseconds.
 */
typedef struct KoreVlmTiming {
  /**
   * The backend accepting the turn to its start.
   */
  uint32_t queue_us;
  /**
   * A restore before the first position was fed.
   */
  uint32_t restore_us;
  /**
   * The start to the first reply id.
   */
  uint32_t first_us;
  /**
   * The start to the prompt's last position.
   */
  uint32_t prefill_us;
  /**
   * The first reply id to the end.
   */
  uint32_t decode_us;
} KoreVlmTiming;

/**
 * One thing a running turn said. Fields a kind does not name are zero or
 * null; `text` and `arguments` are not NUL-terminated and are valid until
 * the next call on the session.
 */
typedef struct KoreVlmEvent {
  /**
   * A `KORE_VLM_EVENT_*`.
   */
  uint32_t kind;
  /**
   * The block, counted from 1 within a reply.
   */
  uint32_t part;
  /**
   * A `KORE_VLM_PART_*`, for an opened block.
   */
  uint32_t part_kind;
  /**
   * A `KORE_VLM_FINISH_*`, for the end.
   */
  uint32_t finish;
  const char *text;
  size_t text_len;
  const char *arguments;
  size_t arguments_len;
  /**
   * Prefill: positions done; context low: positions left.
   */
  uint32_t done;
  /**
   * Prefill: positions in all.
   */
  uint32_t total;
  struct KoreVlmUsage usage;
  struct KoreVlmTiming timing;
} KoreVlmEvent;

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

/**
 * Open a window on the resident model: fund it, read the model's codec
 * (the first time), and lend it until the backend takes it or the
 * deadline passes. `*out` is written on success only.
 *
 * # Safety
 * `out` is writable for one pointer.
 */
KoreVlmStatus kore_vlm_open(uint64_t deadline_ns, struct KoreVlm **out);

/**
 * Close a window: the backend lets it go. Refused `KORE_VLM_STATUS_BUSY`
 * while sessions are open on it.
 *
 * # Safety
 * `vlm` is null or a live handle from `kore_vlm_open`; success consumes it.
 */
KoreVlmStatus kore_vlm_close(struct KoreVlm *vlm);

/**
 * One turn in a session of its own: `prompt` and at most one picture,
 * thinking off, refused before prefill unless the prompt, the picture and
 * a reply fit in `max_tokens` positions (0: as many as the backend and the
 * model allow). The answer's text, NUL-terminated, goes to `out`.
 * `vlm` may be null: a window is opened for this call and closed after.
 *
 * # Safety
 * `prompt` is NUL-terminated; `image` is null or one readable picture whose
 * `rgb` holds `rgb_len` bytes; `out` is writable for `out_len` bytes. All
 * stay the caller's until return.
 */
KoreVlmStatus kore_vlm_once(struct KoreVlm *vlm,
                            const char *prompt,
                            const struct KoreVlmImage *image,
                            uint32_t max_tokens,
                            uint64_t deadline_ns,
                            char *out,
                            size_t out_len);

/**
 * Open a session: its system message (`system` may be null or empty), its
 * context of at most `max_tokens` positions (0: as many as allowed), and
 * whether its turns carry pictures (`vision` non-zero: only a model that
 * takes them will do).
 *
 * # Safety
 * `vlm` is a live handle; `system` is null or NUL-terminated; `out` is
 * writable for one pointer, written on success only.
 */
KoreVlmStatus kore_vlm_session_open(struct KoreVlm *vlm,
                                    const char *system,
                                    uint32_t max_tokens,
                                    uint32_t vision,
                                    uint64_t deadline_ns,
                                    struct KoreVlmSession **out);

/**
 * Send a turn: `prompt`, and at most one picture before it, rendered with
 * thinking off; its reply bounded by `reply_tokens` ids (0: what the
 * context leaves). Refused before anything is sent when it does not fit.
 * Read what it says with `kore_vlm_session_next_event`.
 *
 * # Safety
 * `session` is live; `prompt` is NUL-terminated; `image` is null or one
 * readable picture. All stay the caller's until return.
 */
KoreVlmStatus kore_vlm_session_send(struct KoreVlmSession *session,
                                    const char *prompt,
                                    const struct KoreVlmImage *image,
                                    uint32_t reply_tokens);

/**
 * The running turn's next event, waiting for it. After
 * `KORE_VLM_EVENT_ENDED` (or with no turn sent) this answers
 * `KORE_VLM_STATUS_IDLE`.
 *
 * # Safety
 * `session` is live; `event` is writable for one event.
 */
KoreVlmStatus kore_vlm_session_next_event(struct KoreVlmSession *session,
                                          uint64_t deadline_ns,
                                          struct KoreVlmEvent *event);

/**
 * Close a session, cancelling a turn still running. The handle is gone
 * whatever this answers; a close the deadline cut short finishes on a
 * later call on its window.
 *
 * # Safety
 * `session` is a live handle from `kore_vlm_session_open`.
 */
KoreVlmStatus kore_vlm_session_close(struct KoreVlmSession *session, uint64_t deadline_ns);

/**
 * Copy the last refusal's detail, NUL-terminated, into `out`.
 *
 * # Safety
 * `out` is writable for `capacity` bytes.
 */
KoreVlmStatus kore_vlm_last_error(char *out, size_t capacity);

#ifdef __cplusplus
}  // extern "C"
#endif  // __cplusplus

#endif  /* KORE_VLM_H */
