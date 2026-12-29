/* SPDX-License-Identifier: MPL-2.0 */
/* See docs/files.md for directory, ownership and error rules. */
#ifndef _KORE_SYS_TYPES_H
#define _KORE_SYS_TYPES_H

#include <stddef.h>

/* A byte count or -1: `long` on every kore target, as musl has it. */
typedef long ssize_t;

/* A file offset: 64 bits on every kore target, as musl has it. */
typedef long off_t;

typedef long time_t;

/* A launch's number in this program's child table. */
typedef int pid_t;

/* A file's type and permission bits (`st_mode`). */
typedef unsigned mode_t;
/* A file's identity: the store's stable number for the object. */
typedef unsigned long ino_t;
typedef unsigned long dev_t;
/* kore has no users: both are always 0. */
typedef unsigned uid_t;
typedef unsigned gid_t;
typedef long blkcnt_t;
#if defined(__x86_64__)
typedef unsigned long nlink_t;
typedef long blksize_t;
#else
typedef unsigned int nlink_t;
typedef int blksize_t;
#endif

#endif /* _KORE_SYS_TYPES_H */
