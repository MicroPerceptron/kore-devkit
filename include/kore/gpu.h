/* SPDX-License-Identifier: MPL-2.0 */
#ifndef KORE_GPU_H
#define KORE_GPU_H

#include <kore/accel.h>

#define KORE_GPU_XE_NATIVE 1

#define KORE_GPU_AMD_NATIVE 2

/**
 * All six axes zero selects the package's geometry. Otherwise every axis
 * must be nonzero. Supply a nonzero execution budget in nanoseconds.
 */
typedef struct KoreGpuLaunch {
  uint32_t format;
  uint32_t reserved;
  uint32_t groups[3];
  uint32_t local[3];
  uint64_t timeout_ns;
} KoreGpuLaunch;

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

/**
 * Query the granted GPU. compute_tiles is zero on this path.
 * # Safety
 * Same as kore_accel_query.
 */
KoreAccelStatus kore_gpu_query(KoreAccelInfo *out);

/**
 * Submit a native GPU package and wait for retirement. Binding array
 * indices are slot numbers. A timeout never authorizes replay.
 * # Safety
 * Call on main. Keep the launch, package and bindings immutable, readable
 * and outside the live arena until return. No CPU access to the arena in
 * flight. Read output only on success. Abandon the arena on quarantine.
 */
KoreAccelStatus kore_gpu_run(uint8_t *arena,
                           const struct KoreGpuLaunch *launch,
                           const uint8_t *program,
                           size_t len,
                           const KoreAccelBinding *bindings,
                           size_t count);

#ifdef __cplusplus
}  // extern "C"
#endif  // __cplusplus

#endif /* KORE_GPU_H */
