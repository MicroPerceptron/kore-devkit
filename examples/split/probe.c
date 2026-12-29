/* SPDX-License-Identifier: MIT */
#include "probe.h"
#include <dlfcn.h>
#include <stdio.h>

int probe_export(const char *symbol)
{
    void *scope = dlopenat(KORE_AT_LIBS, NULL, RTLD_NOW | RTLD_LOCAL);
    if (!scope) {
        const char *error = dlerror();
        fprintf(stderr, "%s\n", error ? error : "cannot open program scope");
        return 1;
    }

    dlerror();
    void *address = dlsym(scope, symbol);
    const char *error = dlerror();
    int failed = error != NULL || address == NULL;
    if (failed)
        fprintf(stderr, "%s\n", error ? error : "null address");
    if (dlclose(scope) != 0) {
        error = dlerror();
        fprintf(stderr, "%s\n", error ? error : "cannot close program scope");
        return 1;
    }
    return failed;
}
