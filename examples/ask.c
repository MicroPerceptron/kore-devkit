/* SPDX-License-Identifier: MIT */
#include <kore/vlm.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    if (argc != 2) {
        fputs("usage: ask \"one prompt\"\n", stderr);
        return 2;
    }

    KoreClockReading now;
    const uint64_t budget = 60000000000UL;
    if (kore_time_uptime(&now) != KORE_STATUS_OK ||
        now.error != KORE_CLOCK_ERROR_NONE || now.nanoseconds > UINT64_MAX - budget)
        return 1;

    char answer[4096];
    KoreVlmStatus status = kore_vlm_once(NULL, argv[1], NULL, 0,
                                        now.nanoseconds + budget, answer, sizeof answer);
    if (status == KORE_VLM_STATUS_OK)
        return puts(answer) < 0;
    if (status == KORE_VLM_STATUS_TRUNCATED) {
        puts(answer);
        fputs("answer truncated\n", stderr);
        return 1;
    }
    char detail[256] = {0};
    kore_vlm_last_error(detail, sizeof detail);
    fprintf(stderr, "inference failed (%u) %s\n", (unsigned)status, detail);
    return 1;
}
