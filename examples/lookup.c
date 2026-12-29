/* SPDX-License-Identifier: MIT */
#include <dlfcn.h>
#include <kore.h>
#include <stdio.h>

/* Resolve a named export without assuming the signature of an unknown symbol.
 * With no arguments, look up a known function in the program's own scope. */
int main(int argc, char **argv)
{
    if (argc != 1 && argc != 3)
        return 2;
    const char *library = argc == 3 ? argv[1] : NULL;
    const char *symbol = argc == 3 ? argv[2] : "kore_time_uptime";
    void *handle = dlopenat(KORE_AT_LIBS, library, RTLD_NOW | RTLD_LOCAL);
    if (!handle) {
        const char *why = dlerror();
        fprintf(stderr, "%s\n", why ? why : "dlopenat failed");
        return 1;
    }

    dlerror();
    void *address = dlsym(handle, symbol);
    const char *why = dlerror();
    int failed = 0;
    if (why) {
        fprintf(stderr, "%s\n", why);
        failed = 1;
    } else if (!library && address) {
        KoreClockReading now;
        KoreStatus (*uptime)(KoreClockReading *) =
            (KoreStatus (*)(KoreClockReading *))address;
        failed = uptime(&now) != KORE_STATUS_OK || now.error != KORE_CLOCK_ERROR_NONE;
        if (!failed)
            failed = printf("%lu ns since boot\n", (unsigned long)now.nanoseconds) < 0;
    } else {
        failed = !address || printf("Found %s\n", symbol) < 0;
    }
    if (dlclose(handle) != 0) {
        why = dlerror();
        fprintf(stderr, "%s\n", why ? why : "dlclose failed");
        failed = 1;
    }
    return failed;
}
