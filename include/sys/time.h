/* SPDX-License-Identifier: MPL-2.0 */
#ifndef _KORE_SYS_TIME_H
#define _KORE_SYS_TIME_H

#include <sys/types.h>

typedef long suseconds_t;

struct timeval {
    time_t tv_sec;
    suseconds_t tv_usec;
};

#endif
