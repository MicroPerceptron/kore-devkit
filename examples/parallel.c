/* SPDX-License-Identifier: MIT */
#include <kore.h>
#include <math.h>
#include <stdio.h>

static uint64_t square(void *user, uint32_t i)
{
    const uint32_t *values = user;
    return (uint64_t)values[i] * values[i];
}

static uint64_t add(uint64_t a, uint64_t b) { return a + b; }

int main(void)
{
    uint32_t values[] = {3, 4, 12};
    uint64_t total;
    KoreStatus status = kore_spmd_reduce(3, 0, square, add, values, &total);
    if (status != KORE_STATUS_OK || total > INT32_MAX)
        return 1;
    double length = sqrt((double)(int32_t)total);
    if (!isfinite(length) || length != 13.0)
        return 1;
    return puts("Vector length is 13") < 0;
}
