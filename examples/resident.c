/* SPDX-License-Identifier: MIT */
#include <kore.h>

static void increment(void *user, uint32_t first, uint32_t end)
{
    unsigned *data = user;
    for (uint32_t i = first; i < end; ++i)
        data[i]++;
}

int main(void)
{
    /* Static storage survives even an unconfirmed completion. */
    static unsigned data[128];
    KoreSpmdRegion *region;
    if (kore_spmd_region_create(2, &region) != KORE_STATUS_OK)
        return 1;
    for (unsigned pass = 0; pass < 3; ++pass) {
        KoreStatus status = kore_spmd_region_submit(region, 2, 128, increment, data);
        if (status != KORE_STATUS_QUEUED) {
            kore_spmd_region_destroy(region);
            return 1;
        }
        status = kore_spmd_region_poll(region);
        if (status == KORE_STATUS_BUSY)
            status = kore_spmd_region_wait(region);
        if (status != KORE_STATUS_OK)
            return 1;
    }
    if (kore_spmd_region_destroy(region) != KORE_STATUS_OK)
        return 1;
    for (unsigned i = 0; i < 128; ++i)
        if (data[i] != 3)
            return 1;
    return 0;
}
