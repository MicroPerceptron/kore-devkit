/* SPDX-License-Identifier: MPL-2.0 */
/* See docs/posix.md for supported operations and launch requirements. */
#ifndef _KORE_SYS_MMAN_H
#define _KORE_SYS_MMAN_H

#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MAP_FAILED ((void *) -1)

#define PROT_READ 1
#define PROT_WRITE 2

#define MAP_SHARED 0x01
#define MAP_PRIVATE 0x02

void *mmap(void *address, size_t length, int protection, int flags, int fd, off_t offset);
int munmap(void *address, size_t length);

#ifdef __cplusplus
}
#endif

#endif
