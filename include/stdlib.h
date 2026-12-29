/* SPDX-License-Identifier: MPL-2.0 */
#ifndef _KORE_STDLIB_H
#define _KORE_STDLIB_H

#include <stddef.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

void *malloc(size_t size);
void *calloc(size_t count, size_t size);
void *realloc(void *block, size_t size);
void free(void *block);

#ifdef __cplusplus
#define KORE_NORETURN [[noreturn]]
#else
#define KORE_NORETURN _Noreturn
#endif
KORE_NORETURN void exit(int status);
KORE_NORETURN void _Exit(int status);
KORE_NORETURN void abort(void);
#undef KORE_NORETURN
int atexit(void (*handler)(void));

int atoi(const char *s);
long atol(const char *s);
long strtol(const char *s, char **end, int base);
long long strtoll(const char *s, char **end, int base);
unsigned long strtoul(const char *s, char **end, int base);
unsigned long long strtoull(const char *s, char **end, int base);
double strtod(const char *s, char **end);
float strtof(const char *s, char **end);

void qsort(void *base, size_t count, size_t size,
           int (*compare)(const void *, const void *));

/* The directory this launch was lent under the name `env`. Only that lend
 * answers. A directory named `env` beside the program never does. ENOENT
 * when the launch lent none. */
#define KORE_AT_ENV (-201)

/* Variables in KORE_AT_ENV or in a directory descriptor from openat. There
 * is no getenv. getenvat returns the whole value length and writes a
 * terminated copy cut to size. A result of at least size means the value
 * did not fit. */
ssize_t getenvat(int envfd, const char *name, char *value, size_t size);
int setenvat(int envfd, const char *name, const char *value, int overwrite);
int unsetenvat(int envfd, const char *name);

#ifdef __cplusplus
}
#endif

#endif
