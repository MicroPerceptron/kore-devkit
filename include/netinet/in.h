/* SPDX-License-Identifier: MPL-2.0 */
#ifndef _KORE_NETINET_IN_H
#define _KORE_NETINET_IN_H

#include "../sys/socket.h"
#include <stdint.h>

typedef uint16_t in_port_t;
typedef uint32_t in_addr_t;

#define IPPROTO_TCP 6
#define IPPROTO_UDP 17

struct in_addr {
    in_addr_t s_addr;
};

struct sockaddr_in {
    sa_family_t sin_family;
    in_port_t sin_port;
    struct in_addr sin_addr;
    unsigned char sin_zero[8];
};

#endif
