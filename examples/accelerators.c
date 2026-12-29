/* SPDX-License-Identifier: MIT */
#include <kore/gpu.h>
#include <kore/npu.h>
#include <stdio.h>

static int describe(uint32_t device, const char *name)
{
    KoreAccelInfo info;
    KoreAccelStatus status = kore_accel_query(device, &info);
    if (status != KORE_ACCEL_OK) {
        printf("%s unavailable (status %u)\n", name, (unsigned)status);
        return 0;
    }
    printf("%s %04x:%04x, %u bindings, %lu bytes per buffer, ring ABI %u\n",
           name, info.vendor, info.device, info.max_bindings,
           (unsigned long)info.max_buffer_bytes, info.ring_abi);
    return 1;
}

int main(void)
{
    int gpu = describe(KORE_ACCEL_GPU, "GPU");
    int npu = describe(KORE_ACCEL_NPU, "NPU");
    return !(gpu || npu);
}
