/* SPDX-License-Identifier: MIT */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Print the variable NAME of the environment `env`. A second call may find a
 * longer value than the first measured, so its result is checked too. */
static int print(int env, const char *name)
{
    ssize_t length = getenvat(env, name, NULL, 0);
    if (length < 0)
        return -1;
    char *value = malloc((size_t)length + 1);
    if (!value) {
        errno = ENOMEM;
        return -1;
    }
    ssize_t read = getenvat(env, name, value, (size_t)length + 1);
    int printed = -1;
    if (read > length)
        errno = EAGAIN;
    else if (read >= 0)
        printed = puts(value) < 0 ? -1 : 0;
    free(value);
    return printed;
}

/* env-sdk NAME                      print a variable of the lent environment
 * env-sdk DIRECTORY NAME            print a variable of a directory
 * env-sdk DIRECTORY NAME VALUE      set it
 * env-sdk DIRECTORY -u NAME         unset it */
int main(int argc, char **argv)
{
    if (argc < 2 || argc > 4)
        return 2;
    if (argc == 2) {
        /* KORE_AT_ENV is the directory the launch lent as `env`, and only
         * that: a directory named `env` beside the program does not answer. */
        if (print(KORE_AT_ENV, argv[1]) == 0)
            return 0;
        fprintf(stderr, "%s: %s\n", argv[1], strerror(errno));
        return 1;
    }
    int env = openat(AT_FDCWD, argv[1], O_RDONLY | O_DIRECTORY);
    if (env < 0) {
        fprintf(stderr, "%s: %s\n", argv[1], strerror(errno));
        return 1;
    }

    const char *name = argv[2];
    int result;
    if (argc == 3) {
        result = print(env, name);
    } else if (strcmp(argv[2], "-u") == 0) {
        name = argv[3];
        result = unsetenvat(env, name);
    } else {
        result = setenvat(env, name, argv[3], 1);
    }
    if (result < 0)
        fprintf(stderr, "%s: %s\n", name, strerror(errno));
    if (close(env) < 0)
        result = -1;
    return result < 0;
}
