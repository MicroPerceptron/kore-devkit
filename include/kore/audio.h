/* SPDX-License-Identifier: MPL-2.0 */
/* libkore.so: an audio backend's endpoints, lent to Kore's audio service. Link with -lkore. */

#ifndef KORE_AUDIO_H
#define KORE_AUDIO_H

#pragma once

/* Declarations from libkore (cbindgen 0.29.4). See docs/availability.md. */

#include "../kore.h"

/**
 * `KoreAudioEndpointShape.direction`: the device plays the ring.
 */
#define KORE_AUDIO_PLAYBACK 1

/**
 * `KoreAudioEndpointShape.direction`: the device captures into the
 * ring.
 */
#define KORE_AUDIO_CAPTURE 2

/**
 * `KoreAudioEndpointShape.format`: signed 16-bit little-endian.
 */
#define KORE_AUDIO_FORMAT_S16LE 1

/**
 * `KoreAudioEndpointShape.format`: 24-bit samples in the low bits of a
 * signed 32-bit little-endian word, sign-extended.
 */
#define KORE_AUDIO_FORMAT_S24IN32LE 2

/**
 * `KoreAudioEndpointShape.format`: signed 32-bit little-endian.
 */
#define KORE_AUDIO_FORMAT_S32LE 3

/**
 * `KoreAudioEndpointShape.format`: 32-bit float little-endian.
 */
#define KORE_AUDIO_FORMAT_F32LE 4

/**
 * `KoreAudioEndpointShape.channel_mask`: front centre alone.
 */
#define KORE_AUDIO_CHANNELS_MONO (1 << 2)

/**
 * `KoreAudioEndpointShape.channel_mask`: front left, front right. A
 * mask's positions are WAVEFORMATEXTENSIBLE's (`SPEAKER_FRONT_LEFT` is bit
 * 0), in that order in a frame.
 */
#define KORE_AUDIO_CHANNELS_STEREO ((1 << 0) | (1 << 1))

/**
 * Bytes of `KoreAudioEndpointShape.name`: printable ASCII, then only
 * NULs, so one name has one spelling.
 */
#define KORE_AUDIO_NAME_BYTES 16

/**
 * Where the device ring starts in an endpoint window: one control page in.
 */
#define KORE_AUDIO_RING_OFFSET 4096

/**
 * `KoreAudioCommand.op`: start the device at position zero.
 */
#define KORE_AUDIO_OP_START 1

/**
 * `KoreAudioCommand.op`: stop the device.
 */
#define KORE_AUDIO_OP_STOP 2

/**
 * `kore_audio_endpoint_notify`'s `kind`: the command `seq` started the
 * device.
 */
#define KORE_AUDIO_NOTICE_STARTED 1

/**
 * `kind`: the command `seq` stopped the device.
 */
#define KORE_AUDIO_NOTICE_STOPPED 2

/**
 * `kind`: the device failed, or the command `seq` named an op this driver
 * does not know (`detail` says which); the service withdraws the endpoint.
 */
#define KORE_AUDIO_NOTICE_FAULT 3

/**
 * `KoreAudioClock.state`: stopped.
 */
#define KORE_AUDIO_STOPPED 0

/**
 * `KoreAudioClock.state`: running under the start command `start_seq`.
 */
#define KORE_AUDIO_RUNNING 1

/**
 * `kore_audio_endpoint_attach`'s refusal: a malformed request.
 */
#define KORE_AUDIO_REFUSED_INVALID 1

/**
 * Refusal: a format, layout, rate or period the service does not mix.
 */
#define KORE_AUDIO_REFUSED_FORMAT 2

/**
 * Refusal: no such endpoint.
 */
#define KORE_AUDIO_REFUSED_NO_ENDPOINT 3

/**
 * Refusal: the service holds its most endpoints.
 */
#define KORE_AUDIO_REFUSED_TABLE_FULL 4

/**
 * Refusal: the endpoint is stale, or not this program's.
 */
#define KORE_AUDIO_REFUSED_UNKNOWN 5

/**
 * Refusal: the face is not a backend's.
 */
#define KORE_AUDIO_REFUSED_DENIED 6

/**
 * Refusal: the window did not validate.
 */
#define KORE_AUDIO_REFUSED_WINDOW 7

/**
 * Refusal: not legal in the endpoint's state.
 */
#define KORE_AUDIO_REFUSED_STATE 8

/**
 * Refusal: an endpoint of the same direction and name is attached.
 */
#define KORE_AUDIO_REFUSED_CONFLICT 9

/**
 * Refusal: the face's admission is not yet decided.
 */
#define KORE_AUDIO_REFUSED_PENDING 10

/**
 * Refusal: the service is not there.
 */
#define KORE_AUDIO_REFUSED_UNAVAILABLE 11

/**
 * What a `kore_audio_*` call answered.
 */
enum KoreAudioStatus
#if defined(__cplusplus) || __STDC_VERSION__ >= 202311L
  : uint32_t
#endif // defined(__cplusplus) || __STDC_VERSION__ >= 202311L
 {
  /**
   * Done.
   */
  KORE_AUDIO_STATUS_OK = 0,
  /**
   * A null handle or pointer, a window that is not page-aligned or not
   * exactly the endpoint's size, a shape the service would not attach,
   * or a handle that is not attached (`withdraw`). Nothing changed.
   */
  KORE_AUDIO_STATUS_INVALID_ARGUMENT = 1,
  /**
   * No audio face: the launch carried no audio backend face, or this is
   * not a Kore program.
   */
  KORE_AUDIO_STATUS_UNAVAILABLE = 2,
  /**
   * The window does not lie in the memory the program lent its device.
   */
  KORE_AUDIO_STATUS_NOT_LENT = 3,
  /**
   * The audio service refused the endpoint; the refusal is
   * `KORE_AUDIO_REFUSED_*`.
   */
  KORE_AUDIO_STATUS_REFUSED = 4,
  /**
   * Another thread is using the handle, or the handle is attached
   * already (`attach`).
   */
  KORE_AUDIO_STATUS_BUSY = 5,
  /**
   * No command is waiting.
   */
  KORE_AUDIO_STATUS_EMPTY = 6,
  /**
   * The notice channel is full: the service has stopped reading it.
   */
  KORE_AUDIO_STATUS_FULL = 7,
};
#ifndef __cplusplus
#if __STDC_VERSION__ >= 202311L
typedef enum KoreAudioStatus KoreAudioStatus;
#else
typedef uint32_t KoreAudioStatus;
#endif // __STDC_VERSION__ >= 202311L
#endif // __cplusplus

/**
 * An endpoint window this program formatted, and whether it is attached.
 */
typedef struct KoreAudioEndpoint KoreAudioEndpoint;

/**
 * An endpoint, as the window's header describes it to the service.
 */
typedef struct KoreAudioEndpointShape {
  /**
   * `KORE_AUDIO_PLAYBACK` or `KORE_AUDIO_CAPTURE`.
   */
  uint32_t direction;
  /**
   * The ring's sample encoding, `KORE_AUDIO_FORMAT_*`.
   */
  uint32_t format;
  /**
   * The device's channel positions, `KORE_AUDIO_CHANNELS_*` or any
   * mask of up to eight positions.
   */
  uint32_t channel_mask;
  /**
   * Frames a second.
   */
  uint32_t rate;
  /**
   * Frames the ring holds before it wraps.
   */
  uint32_t ring_frames;
  /**
   * The shortest buffer the device serves without glitching.
   */
  uint32_t period_min;
  /**
   * The longest buffer one client submission may carry; at most half
   * the ring.
   */
  uint32_t period_max;
  /**
   * Frames between the ring and the converter.
   */
  uint32_t latency_frames;
  /**
   * Which binding of the device this is; a new one after a reset.
   */
  uint32_t generation;
  /**
   * Printable ASCII, then only NULs: `virtual-out`.
   */
  uint8_t name[KORE_AUDIO_NAME_BYTES];
} KoreAudioEndpointShape;

/**
 * One command of the service's: `KORE_AUDIO_OP_*`, numbered in one
 * sequence across a program's endpoints.
 */
typedef struct KoreAudioCommand {
  /**
   * The command's number: a notice that answers it repeats it.
   */
  uint32_t seq;
  /**
   * `KORE_AUDIO_OP_START` or `KORE_AUDIO_OP_STOP`.
   */
  uint32_t op;
} KoreAudioCommand;

/**
 * The clock the service mixes against.
 */
typedef struct KoreAudioClock {
  /**
   * `KORE_AUDIO_RUNNING` or `KORE_AUDIO_STOPPED`.
   */
  uint32_t state;
  /**
   * The start command the device runs under.
   */
  uint32_t start_seq;
  /**
   * Frames the device's converter has passed since that start.
   */
  uint64_t frames;
  /**
   * Uptime, in ns, at which `frames` was exact.
   */
  uint64_t at_ns;
} KoreAudioClock;

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

/**
 * Bytes the window of `shape` occupies: its control page and its ring, in
 * whole pages. Zero for a shape the service would not attach.
 *
 * # Safety
 * `shape` is null or readable for one shape.
 */
size_t kore_audio_endpoint_bytes(const struct KoreAudioEndpointShape *shape);

/**
 * Format the window of `bytes` at `window` for `shape`, and answer a
 * handle over it in `*out` (on success only). The window must be
 * page-aligned and exactly `kore_audio_endpoint_bytes(shape)` long. Its
 * ring, from `KORE_AUDIO_RING_OFFSET`, is left as it was.
 *
 * # Safety
 * `shape` is readable for one shape and `out` writable for one pointer.
 * `window` is `bytes` of memory this program has mapped read-write, which
 * it keeps mapped until the handle is closed and touches meanwhile only in
 * the ring.
 */
KoreAudioStatus kore_audio_endpoint_open(uint8_t *window,
                                         size_t bytes,
                                         const struct KoreAudioEndpointShape *shape,
                                         struct KoreAudioEndpoint **out);

/**
 * Lend the window to the audio service, and answer the service's name for
 * the endpoint in `*out` (null if unused). On
 * `KORE_AUDIO_STATUS_REFUSED`, `*refusal_out` (null if unused) is the
 * `KORE_AUDIO_REFUSED_*` the service answered. Publish the clock first: a
 * start may arrive the moment the endpoint is attached.
 *
 * # Safety
 * `endpoint` is a live handle; `out` and `refusal_out` are null or writable
 * for one value each.
 */
KoreAudioStatus kore_audio_endpoint_attach(struct KoreAudioEndpoint *endpoint,
                                           uint16_t *out,
                                           uint32_t *refusal_out);

/**
 * Take the endpoint back from the service. Its streams detach, and the
 * service lets its view of the window go.
 *
 * # Safety
 * `endpoint` is a live handle.
 */
KoreAudioStatus kore_audio_endpoint_withdraw(struct KoreAudioEndpoint *endpoint);

/**
 * Read the service's next command into `*out` without taking it.
 * `KORE_AUDIO_STATUS_EMPTY` when none waits.
 *
 * # Safety
 * `endpoint` is a live handle; `out` is writable for one command.
 */
KoreAudioStatus kore_audio_endpoint_peek(struct KoreAudioEndpoint *endpoint,
                                         struct KoreAudioCommand *out);

/**
 * Take the service's next command into `*out`. `KORE_AUDIO_STATUS_EMPTY`
 * when none waits. Answer each with `kore_audio_endpoint_notify` once it
 * is done, and publish the clock it left.
 *
 * # Safety
 * `endpoint` is a live handle; `out` is writable for one command.
 */
KoreAudioStatus kore_audio_endpoint_command(struct KoreAudioEndpoint *endpoint,
                                            struct KoreAudioCommand *out);

/**
 * Set the clock the service mixes against: the device's position and the
 * uptime it was exact at. A stopped clock's other fields are not read.
 *
 * # Safety
 * `endpoint` is a live handle; `clock` is readable for one clock.
 */
KoreAudioStatus kore_audio_endpoint_publish(struct KoreAudioEndpoint *endpoint,
                                            const struct KoreAudioClock *clock);

/**
 * Answer the command `seq`: `KORE_AUDIO_NOTICE_*`, with `detail` for a
 * fault. `KORE_AUDIO_STATUS_FULL` when the service has stopped reading.
 *
 * # Safety
 * `endpoint` is a live handle.
 */
KoreAudioStatus kore_audio_endpoint_notify(struct KoreAudioEndpoint *endpoint,
                                           uint32_t seq,
                                           uint32_t kind,
                                           uint32_t detail);

/**
 * Free the handle, withdrawing the endpoint first if it is attached. The
 * window stays the program's. On a withdrawal the service refused or
 * could not answer, the handle is freed all the same and the answer is
 * returned: the service lets the endpoint go when the program's face
 * retires, and the device's memory stays held until then.
 *
 * # Safety
 * `endpoint` is null or a live handle; on return it is gone.
 */
KoreAudioStatus kore_audio_endpoint_close(struct KoreAudioEndpoint *endpoint);

#ifdef __cplusplus
}  // extern "C"
#endif  // __cplusplus

#endif  /* KORE_AUDIO_H */
