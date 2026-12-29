/* SPDX-License-Identifier: MPL-2.0 */
#ifndef KORE_NPU_H
#define KORE_NPU_H

#include <kore/accel.h>

#define KORE_NPU_VPUX_ELF 1

#define KORE_NPU_XDNA_SELECTOR 2

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

/**
 * Query this program's NPU without creating a context. Call from main.
 * # Safety
 * out must be writable for one result. Written only on success.
 */
KoreNpuStatus kore_npu_query(struct KoreNpuInfo *out);

/**
 * Allocate one shared tensor arena. Requires heap, memory and accelerator grants. The arena
 * stays mapped across runs. Only one allocation may be live at a time.
 * # Safety
 * out must be writable for one pointer. Only access the requested byte range.
 */
KoreNpuStatus kore_npu_alloc(size_t bytes, uint8_t **out);

/**
 * Release this program's idle arena. All its pointers expire on success.
 * # Safety
 * Pass the live base pointer from kore_npu_alloc with no outstanding users.
 */
KoreNpuStatus kore_npu_free(uint8_t *arena);

/**
 * Load, run and retire one graph on the negotiated native NPU ring.
 * VPUX takes an ELF. XDNA takes a 16-byte pinned selector and three
 * page-aligned, disjoint operands (read, read, write). Tensor lengths are
 * actual bytes, with each XDNA import rounded up to a page within the arena.
 * # Safety
 * Call from main. Keep program and bindings readable, immutable and outside
 * the arena until return. No CPU access to the arena during this call.
 * Read output only on success. On quarantine abandon the entire arena.
 */
KoreNpuStatus kore_npu_run(uint8_t *arena,
                           uint32_t kind,
                           const uint8_t *program,
                           size_t len,
                           const struct KoreNpuBinding *bindings,
                           size_t count);

/**
 * Copy the latest host-side NPU diagnostic as a terminated byte string.
 * # Safety
 * out is writable for capacity bytes outside the tensor arena.
 */
KoreNpuStatus kore_npu_last_error(uint8_t *out, size_t capacity);

#ifdef __cplusplus
}  // extern "C"
#endif  // __cplusplus

#endif /* KORE_NPU_H */
