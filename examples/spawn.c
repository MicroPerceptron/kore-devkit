/* SPDX-License-Identifier: MIT */
#include <errno.h>
#include <spawn.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>

int main(int argc, char **argv)
{
    if (argc < 2) {
        fputs("usage: run-child NAME [ARGS...]\n", stderr);
        return 2;
    }

    pid_t child;
    int rc = posix_spawnp(&child, argv[1], NULL, NULL, argv + 1, NULL);
    if (rc != 0) {
        fprintf(stderr, "spawn %s: %s (%d)\n", argv[1], strerror(rc), rc);
        return 1;
    }

    int status;
    if (waitpid(child, &status, 0) != child) {
        fprintf(stderr, "waitpid: %d\n", errno);
        return 1;
    }
    if (WIFEXITED(status))
        return WEXITSTATUS(status);
    if (WIFSIGNALED(status))
        fprintf(stderr, "child terminated (%d)\n", WTERMSIG(status));
    return 1;
}
