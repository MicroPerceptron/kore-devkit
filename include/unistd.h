/* SPDX-License-Identifier: MPL-2.0 */
/* See docs/files.md for directory, ownership and error rules. */
#ifndef _KORE_UNISTD_H
#define _KORE_UNISTD_H

#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

#define F_OK 0
#define R_OK 4
#define W_OK 2
#define X_OK 1

int close(int fd);
ssize_t read(int fd, void *buffer, size_t count);
ssize_t write(int fd, const void *buffer, size_t count);
ssize_t pread(int fd, void *buffer, size_t count, off_t offset);
ssize_t pwrite(int fd, const void *buffer, size_t count, off_t offset);
off_t lseek(int fd, off_t offset, int whence);
int ftruncate(int fd, off_t length);
int fsync(int fd);
int fdatasync(int fd);

int unlinkat(int dirfd, const char *path, int flags);
int linkat(int olddirfd, const char *oldpath, int newdirfd, const char *newpath, int flags);
int faccessat(int dirfd, const char *path, int mode, int flags);
ssize_t readlinkat(int dirfd, const char *__restrict path, char *__restrict buffer, size_t size);

#ifdef __cplusplus
}
#endif

#endif /* _KORE_UNISTD_H */
