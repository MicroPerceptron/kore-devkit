/* SPDX-License-Identifier: MIT */
#include "probe.h"
#include <stdio.h>

int main(int argc, char **argv)
{
    if (argc > 2)
        return 2;
    const char *symbol = argc == 2 ? argv[1] : "kore_time_uptime";
    if (probe_export(symbol))
        return 1;
    return printf("Found %s\n", symbol) < 0;
}
