/* SPDX-License-Identifier: MPL-2.0 */
#ifndef KORE_STDDEF_H
#define KORE_STDDEF_H

typedef __SIZE_TYPE__ size_t;
typedef __PTRDIFF_TYPE__ ptrdiff_t;
typedef union { long double __ld; long long __ll; } max_align_t;
#ifndef __cplusplus
typedef __WCHAR_TYPE__ wchar_t;
#define NULL ((void *)0)
#else
#define NULL nullptr
#endif
#define offsetof(type, member) __builtin_offsetof(type, member)

#endif
