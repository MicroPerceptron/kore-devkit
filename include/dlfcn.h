/* SPDX-License-Identifier: MPL-2.0 */
/* Kore dynamic loading API. See docs/libraries.md for availability. */
#ifndef _KORE_DLFCN_H
#define _KORE_DLFCN_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Choose exactly one binding mode. Both resolve all symbols at open. */
#define RTLD_LAZY     0x0001
#define RTLD_NOW      0x0002
#define RTLD_LOCAL    0
#define RTLD_GLOBAL   0x0100
#define RTLD_NODELETE 0x1000

/* Lookup scope only. Never pass this to dlclose. */
#define RTLD_DEFAULT ((void *)0)

/* The read-only library view. Also available in <kore/program.h>. */
#define KORE_AT_LIBS (-200)

/* Use KORE_AT_LIBS, AT_FDCWD from <fcntl.h>, or
 * an open directory. Supply one name, or NULL for the program itself. */
void *dlopenat(int dirfd, const char *name, int flags);

/* Clear dlerror before lookup and read it once afterwards. */
void *dlsym(void *__restrict handle, const char *__restrict name);

/* Release one reference. Zero indicates success. */
int dlclose(void *handle);

/* Consume the calling thread's last error. The returned message belongs
 * to the thread and can be overwritten by its next loader failure. */
char *dlerror(void);

#ifdef __cplusplus
}
#endif

#endif
