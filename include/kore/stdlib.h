/* SPDX-License-Identifier: MPL-2.0 */
/* Declare the C library first so the aliases never rewrite its prototypes. */
#ifndef KORE_STDLIB_H
#define KORE_STDLIB_H
#include <stdlib.h>
#include "../kore.h"
#define malloc kore_alloc_malloc
#define calloc kore_alloc_calloc
#define realloc kore_alloc_realloc
#define free kore_alloc_free
#endif
