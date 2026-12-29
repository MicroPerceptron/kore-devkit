/* SPDX-License-Identifier: MPL-2.0 */
#ifndef KORE_ARPA_INET_H
#define KORE_ARPA_INET_H

#include <netinet/in.h>

/* Kore's supported targets are little-endian. */
static inline uint16_t htons(uint16_t x)
{
    return (uint16_t)((x << 8) | (x >> 8));
}

static inline uint32_t htonl(uint32_t x)
{
    return ((uint32_t)htons((uint16_t)x) << 16) | htons((uint16_t)(x >> 16));
}

static inline uint16_t ntohs(uint16_t x) { return htons(x); }
static inline uint32_t ntohl(uint32_t x) { return htonl(x); }

#endif
