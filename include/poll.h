/* SPDX-License-Identifier: MPL-2.0 */
/* See docs/posix.md for supported operations and launch requirements. */
#ifndef _KORE_POLL_H
#define _KORE_POLL_H

#ifdef __cplusplus
extern "C" {
#endif

#define POLLIN 0x001
#define POLLOUT 0x004
#define POLLERR 0x008
#define POLLNVAL 0x020

typedef unsigned long nfds_t;

struct pollfd {
    int fd;
    short events;
    short revents;
};

int poll(struct pollfd *fds, nfds_t count, int timeout);

#ifdef __cplusplus
}
#endif

#endif
