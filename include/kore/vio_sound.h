/* SPDX-License-Identifier: MPL-2.0 */
/* <kore/vio_sound.h>: the virtual sound device, for a driver in C.
 *
 * The sound device is a virtual device with no hardware behind it
 * (`device/virtual/sound` beneath KORE_AT_HELD, <kore/program.h>): a
 * stereo, 16-bit, 48 kHz output and an input in loopback, whose input
 * records exactly what its output played. A driver brings it up over its
 * register block and drives it through one virtqueue: one command is one
 * chain, a request the device reads and a response it writes.
 *
 * A stream's position is the frames its converter has passed since START,
 * on the device's clock; nothing else about the device moves by itself.
 * WRITE gives the output the frames from `position` on, which must be
 * frames it has reached, as a DMA engine reads at its position: PCM the
 * driver points the chain's descriptors at (the audio service's endpoint
 * ring, <kore/audio.h>), so no frame is copied. READ fills the room after
 * the response with the input's frames from `position` on; while the
 * output runs the input reads no further than the output was given, and
 * `frames` says how many it moved.
 *
 * Every word is little-endian, and no frame has padding: the structures
 * are packed, and each asserts its size and its fields' offsets.
 *
 * See docs/devices.md for the launch and queue protocol. */
#ifndef KORE_VIO_SOUND_H
#define KORE_VIO_SOUND_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
#define KORE_WIRE_ASSERT static_assert
#else
#define KORE_WIRE_ASSERT _Static_assert
#endif

/* The device's name in the register block, and its configuration's version. */
#define KORE_SOUND_DEVICE_ID 0x20646e73u /* "snd " */
#define KORE_SOUND_VERSION 1

/* Its streams, and what both carry. */
#define KORE_SOUND_STREAM_OUTPUT 0
#define KORE_SOUND_STREAM_INPUT 1 /* in loopback, what the output played */
#define KORE_SOUND_FORMAT_S16LE 1 /* <kore/audio.h>'s KORE_AUDIO_FORMAT_S16LE */
#define KORE_SOUND_RATE 48000 /* frames a second */
#define KORE_SOUND_CHANNELS 2 /* front left, front right */
#define KORE_SOUND_FRAME_BYTES 4
#define KORE_SOUND_HISTORY_FRAMES 65536 /* how far behind the output the input may read */

/* Commands: a request's `op`. */
#define KORE_SOUND_OP_START 1 /* start the stream's clock at position 0, now */
#define KORE_SOUND_OP_STOP 2
#define KORE_SOUND_OP_POSITION 3 /* where the stream is */
#define KORE_SOUND_OP_WRITE 4 /* the output played the frames that follow */
#define KORE_SOUND_OP_READ 5 /* fill the room that follows with the input's frames */

/* A response's `status`. */
#define KORE_SOUND_STATUS_OK 0
#define KORE_SOUND_STATUS_UNSUPPORTED 1 /* no such op or stream, or the wrong way */
#define KORE_SOUND_STATUS_INVALID 2 /* a reserved field, or a payload not whole frames */
#define KORE_SOUND_STATUS_STATE 3 /* the stream is not running */
#define KORE_SOUND_STATUS_RANGE 4 /* frames not reached, or before what was already moved */

/* The device configuration, at the register block's `config`. */
struct kore_sound_config {
    uint32_t version; /* KORE_SOUND_VERSION */
    uint32_t streams; /* 2: KORE_SOUND_STREAM_OUTPUT and _INPUT */
    uint32_t rate; /* KORE_SOUND_RATE */
    uint32_t channels; /* KORE_SOUND_CHANNELS */
    uint32_t format; /* KORE_SOUND_FORMAT_S16LE */
    uint32_t history_frames; /* KORE_SOUND_HISTORY_FRAMES */
    uint32_t latency_frames; /* output to converter, converter to input: 0 */
    uint32_t reserved; /* 0 */
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_sound_config) == 32, "config");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_config, version) == 0, "config.version");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_config, streams) == 4, "config.streams");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_config, rate) == 8, "config.rate");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_config, channels) == 12, "config.channels");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_config, format) == 16, "config.format");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_config, history_frames) == 20, "config.history_frames");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_config, latency_frames) == 24, "config.latency_frames");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_config, reserved) == 28, "config.reserved");

/* The readable head of every command. For WRITE, the frames the output plays follow it, in as many descriptors as the driver likes. */
struct kore_sound_request {
    uint32_t op; /* KORE_SOUND_OP_* */
    uint32_t stream; /* KORE_SOUND_STREAM_* */
    uint64_t position; /* WRITE and READ: the stream position of the first frame; else 0 */
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_sound_request) == 16, "request");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_request, op) == 0, "request.op");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_request, stream) == 4, "request.stream");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_request, position) == 8, "request.position");

/* The writable head of every command's answer. For READ, room for the input's frames follows it. */
struct kore_sound_response {
    uint32_t status; /* KORE_SOUND_STATUS_* */
    uint32_t frames; /* frames the command moved */
    uint64_t position; /* frames the stream's converter has passed since it started */
    uint64_t at_ns; /* uptime, in ns, at which `position` was exact */
    uint32_t gaps; /* output: frames played no write gave; input: frames read never played */
    uint32_t reserved; /* 0 */
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_sound_response) == 32, "response");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_response, status) == 0, "response.status");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_response, frames) == 4, "response.frames");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_response, position) == 8, "response.position");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_response, at_ns) == 16, "response.at_ns");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_response, gaps) == 24, "response.gaps");
KORE_WIRE_ASSERT(offsetof(struct kore_sound_response, reserved) == 28, "response.reserved");

#undef KORE_WIRE_ASSERT
#endif /* KORE_VIO_SOUND_H */
