/* SPDX-License-Identifier: MPL-2.0 */
#ifndef KORE_ACCEL_H
#define KORE_ACCEL_H

#include <kore.h>

#define KORE_NPU_READ 1

#define KORE_NPU_WRITE 2

#define KORE_NPU_READ_WRITE 3

#define KORE_ACCEL_GPU 1

#define KORE_ACCEL_NPU 2

/**
 * Results of a main-thread call. Quarantined means the arena and session
 * belong to process containment. Never access the arena again in that case.
 */
enum KoreNpuStatus
#if defined(__cplusplus) || __STDC_VERSION__ >= 202311L
  : uint32_t
#endif // defined(__cplusplus) || __STDC_VERSION__ >= 202311L
 {
  KORE_NPU_STATUS_OK = 0,
  KORE_NPU_STATUS_INVALID_ARGUMENT = 1,
  KORE_NPU_STATUS_UNAVAILABLE = 2,
  KORE_NPU_STATUS_BUSY = 3,
  KORE_NPU_STATUS_MEMORY = 4,
  KORE_NPU_STATUS_QUERY = 5,
  KORE_NPU_STATUS_ARTIFACT = 6,
  KORE_NPU_STATUS_SETUP = 7,
  KORE_NPU_STATUS_EXECUTION = 8,
  KORE_NPU_STATUS_QUARANTINED = 9,
  KORE_NPU_STATUS_RING_UNAVAILABLE = 10,
};
#ifndef __cplusplus
#if __STDC_VERSION__ >= 202311L
typedef enum KoreNpuStatus KoreNpuStatus;
#else
typedef uint32_t KoreNpuStatus;
#endif // __STDC_VERSION__ >= 202311L
#endif // __cplusplus

/**
 * A snapshot of the device conveyed at launch. Zero tiles means unknown.
 * ring_abi is zero unless the provider advertised an execution ring.
 */
typedef struct KoreNpuInfo {
  uint8_t uuid[16];
  uint32_t vendor;
  uint32_t device;
  uint32_t compute_tiles;
  uint32_t ring_abi;
  uint64_t capabilities;
  uint64_t max_buffer_bytes;
  uint64_t max_artifact_bytes;
  uint32_t max_bindings;
  uint32_t max_contexts;
} KoreNpuInfo;

/**
 * A binding in the allocated arena. Set reserved to zero. Slot order
 * matches the program's ports. Access is one of the KORE_ACCEL access modes.
 */
typedef struct KoreNpuBinding {
  uint64_t offset;
  uint64_t bytes;
  uint32_t access;
  uint32_t reserved;
} KoreNpuBinding;

/* Preserve the original public type identities across both devices. */
typedef KoreNpuStatus KoreAccelStatus;
typedef KoreNpuInfo KoreAccelInfo;
typedef KoreNpuBinding KoreAccelBinding;
#define KORE_ACCEL_READ KORE_NPU_READ
#define KORE_ACCEL_WRITE KORE_NPU_WRITE
#define KORE_ACCEL_READ_WRITE KORE_NPU_READ_WRITE
#define KORE_ACCEL_OK KORE_NPU_STATUS_OK
#define KORE_ACCEL_INVALID_ARGUMENT KORE_NPU_STATUS_INVALID_ARGUMENT
#define KORE_ACCEL_UNAVAILABLE KORE_NPU_STATUS_UNAVAILABLE
#define KORE_ACCEL_BUSY KORE_NPU_STATUS_BUSY
#define KORE_ACCEL_MEMORY KORE_NPU_STATUS_MEMORY
#define KORE_ACCEL_QUERY KORE_NPU_STATUS_QUERY
#define KORE_ACCEL_ARTIFACT KORE_NPU_STATUS_ARTIFACT
#define KORE_ACCEL_SETUP KORE_NPU_STATUS_SETUP
#define KORE_ACCEL_EXECUTION KORE_NPU_STATUS_EXECUTION
#define KORE_ACCEL_QUARANTINED KORE_NPU_STATUS_QUARANTINED
#define KORE_ACCEL_RING_UNAVAILABLE KORE_NPU_STATUS_RING_UNAVAILABLE

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

/**
 * Query KORE_ACCEL_GPU or KORE_ACCEL_NPU from main. No context is created.
 * # Safety
 * out is writable for one snapshot. Written only on success.
 */
KoreAccelStatus kore_accel_query(uint32_t device, KoreAccelInfo *out);

/**
 * Allocate one CPU-mapped arena for sequential GPU and NPU use. Each
 * device still needs its own grant. Only one arena may be live.
 * # Safety
 * out is writable for one pointer. Access only the requested range.
 */
KoreAccelStatus kore_accel_alloc(size_t bytes, uint8_t **out);

/**
 * Free the idle arena. Never free a quarantined arena.
 * # Safety
 * Pass its exact live base with no outstanding users.
 */
KoreAccelStatus kore_accel_free(uint8_t *arena);

/**
 * Copy the most recent device diagnostic, including a terminator.
 * # Safety
 * out is writable for capacity bytes outside the arena.
 */
KoreAccelStatus kore_accel_last_error(uint8_t *out, size_t capacity);

#ifdef __cplusplus
}  // extern "C"
#endif  // __cplusplus

#endif /* KORE_ACCEL_H */
