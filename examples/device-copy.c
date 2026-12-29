/* SPDX-License-Identifier: MIT */
/* Supply a trusted native package with one 4096-byte input and one
   4096-byte output that copies slot 0 to slot 1. See docs/devices.md. */
#include <kore/program.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct package {
    const char *path;
    size_t limit, length, used;
    KoreFsHandle handle;
    uint8_t *data;
    KoreStatus status;
};

static void load(KoreFsContext *ctx, const KoreFsCompletion *done, void *user)
{
    struct package *p = user;
    p->status = KORE_STATUS_REFUSED;
    if (done->status != KORE_STATUS_OK)
        return;
    switch (done->operation) {
    case KORE_OP_START:
        p->status = kore_fs_open(ctx, (const uint8_t *)p->path, strlen(p->path), KORE_FS_READ);
        return;
    case KORE_OP_OPEN:
        if (!done->length || done->length > p->limit)
            return;
        p->handle = done->handle;
        p->length = done->length;
        p->data = malloc(p->length);
        if (!p->data)
            return;
        break;
    case KORE_OP_READ:
        if (!done->count || done->count > p->length - p->used ||
            kore_fs_read_data(ctx, p->data + p->used, p->length - p->used) != KORE_STATUS_OK)
            return;
        p->used += done->count;
        if (p->used == p->length) {
            p->status = KORE_STATUS_OK;
            return;
        }
        break;
    default:
        return;
    }
    size_t bytes = p->length - p->used;
    if (bytes > KORE_FS_BUFFER_CAPACITY)
        bytes = KORE_FS_BUFFER_CAPACITY;
    p->status = kore_fs_read(ctx, p->handle, p->used, bytes);
}

static int run(uint32_t format, const struct package *p)
{
    const KoreAccelBinding ports[] = {
        {0, 4096, KORE_ACCEL_READ, 0},
        {4096, 4096, KORE_ACCEL_WRITE, 0}
    };
    uint8_t *arena;
    if (kore_accel_alloc(8192, &arena) != KORE_ACCEL_OK)
        return 1;
    for (size_t i = 0; i < 4096; ++i)
        arena[i] = (uint8_t)(i + 1);
    memset(arena + 4096, 0, 4096);

    KoreAccelStatus status;
    if (format) {
        KoreGpuLaunch launch = { .format = format, .timeout_ns = 1000000000UL };
        status = kore_gpu_run(arena, &launch, p->data, p->length, ports, 2);
    } else {
        status = kore_npu_run(arena, KORE_NPU_VPUX_ELF, p->data, p->length, ports, 2);
    }
    if (status != KORE_ACCEL_OK) {
        uint8_t reason[256] = {0};
        kore_accel_last_error(reason, sizeof reason);
        fprintf(stderr, "Device status %u, %s\n", (unsigned)status, (char *)reason);
        if (status == KORE_ACCEL_QUARANTINED)
            return 1;
    }
    int failed = status != KORE_ACCEL_OK || memcmp(arena, arena + 4096, 4096);
    return kore_accel_free(arena) != KORE_ACCEL_OK || failed;
}

int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    uint32_t format;
    if (!strcmp(argv[1], "xe"))
        format = KORE_GPU_XE_NATIVE;
    else if (!strcmp(argv[1], "amd"))
        format = KORE_GPU_AMD_NATIVE;
    else if (!strcmp(argv[1], "vpux"))
        format = 0;
    else
        return 2;

    KoreAccelInfo info;
    KoreAccelStatus status = format ? kore_gpu_query(&info) : kore_npu_query(&info);
    if (status != KORE_ACCEL_OK || !info.ring_abi || info.max_bindings < 2 ||
        info.max_buffer_bytes < 8192)
        return 1;
    struct package p = { .path = argv[2], .limit = info.max_artifact_bytes,
                         .status = KORE_STATUS_REFUSED };
    KoreFsError error;
    int failed = kore_fs_run(load, &p, &error) != KORE_STATUS_OK ||
                 p.status != KORE_STATUS_OK || run(format, &p);
    free(p.data);
    return failed;
}
