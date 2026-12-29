/* SPDX-License-Identifier: MPL-2.0 */
/* See docs/files.md for directory, ownership and error rules. */
#ifndef _KORE_FCNTL_H
#define _KORE_FCNTL_H

#ifdef __cplusplus
extern "C" {
#endif

#define O_RDONLY 00
#define O_WRONLY 01
#define O_RDWR 02

#define O_CREAT 0100
#define O_EXCL 0200
#define O_NOCTTY 0400
#define O_TRUNC 01000
#define O_APPEND 02000
#define O_NONBLOCK 04000
#define O_DSYNC 010000
#define O_SYNC 04010000
#define O_CLOEXEC 02000000
/* The two bits musl places by instruction set. */
#if defined(__aarch64__)
#define O_DIRECTORY 040000
#define O_NOFOLLOW 0100000
#else
#define O_DIRECTORY 0200000
#define O_NOFOLLOW 0400000
#endif

/* The program's root, where a directory descriptor is asked for. */
#define AT_FDCWD (-100)
#define AT_SYMLINK_NOFOLLOW 0x100
#define AT_REMOVEDIR 0x200
#define AT_SYMLINK_FOLLOW 0x400
#define AT_EACCESS 0x200
#define AT_EMPTY_PATH 0x1000

int openat(int dirfd, const char *path, int flags, ...);

#ifdef __cplusplus
}
#endif

#endif /* _KORE_FCNTL_H */
