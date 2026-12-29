/* SPDX-License-Identifier: MIT */
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    if (argc > 2)
        return 2;
    int fd = openat(AT_FDCWD, argc == 2 ? argv[1] : ".", O_RDONLY | O_DIRECTORY);
    if (fd < 0) {
        fprintf(stderr, "openat failed: %s\n", strerror(errno));
        return 1;
    }
    DIR *dir = fdopendir(fd);
    if (!dir) {
        fprintf(stderr, "fdopendir failed: %s\n", strerror(errno));
        close(fd);
        return 1;
    }

    int failed = 0;
    for (;;) {
        errno = 0;
        struct dirent *entry = readdir(dir);
        if (!entry) {
            if (errno) {
                fprintf(stderr, "readdir failed: %s\n", strerror(errno));
                failed = 1;
            }
            break;
        }
        struct stat st;
        if (fstatat(dirfd(dir), entry->d_name, &st, 0) < 0) {
            /* A name may have disappeared since this page was read. */
            if (errno == ENOENT)
                continue;
            fprintf(stderr, "%s: %s\n", entry->d_name, strerror(errno));
            failed = 1;
            break;
        }
        if (printf("%ld\t%s%s\n", (long)st.st_size, entry->d_name,
                   S_ISDIR(st.st_mode) ? "/" : "") < 0) {
            failed = 1;
            break;
        }
    }
    if (closedir(dir) < 0)
        failed = 1;
    return failed;
}
