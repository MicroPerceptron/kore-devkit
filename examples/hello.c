/* SPDX-License-Identifier: MIT */
#include <kore.h>
#include <stdio.h>

int main(void)
{
    KoreClockReading now;
    if (kore_time_uptime(&now) != KORE_STATUS_OK ||
        now.error != KORE_CLOCK_ERROR_NONE)
        return 1;
    return printf("Hello from Kore, %lu seconds after boot.\n",
                  now.nanoseconds / 1000000000UL) < 0;
}
