/* SPDX-License-Identifier: MPL-2.0 */
#ifndef KORE_TIME_H
#define KORE_TIME_H

#include <sys/stat.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int clockid_t;
#define CLOCK_REALTIME 0
#define CLOCK_MONOTONIC 1

int clock_gettime(clockid_t clock, struct timespec *out);
time_t time(time_t *out);

#ifdef __cplusplus
}
#endif
#endif
