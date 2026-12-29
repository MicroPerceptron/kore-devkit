/* SPDX-License-Identifier: MPL-2.0 */
#ifndef KORE_STDARG_H
#define KORE_STDARG_H

typedef __builtin_va_list va_list;
#define va_start __builtin_va_start
#define va_copy __builtin_va_copy
#define va_arg __builtin_va_arg
#define va_end __builtin_va_end

#endif
