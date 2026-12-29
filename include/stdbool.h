/* SPDX-License-Identifier: MPL-2.0 */
#ifndef KORE_STDBOOL_H
#define KORE_STDBOOL_H

#if !defined(__cplusplus) && __STDC_VERSION__ < 202311L
#define bool _Bool
#define false 0
#define true 1
#endif
#define __bool_true_false_are_defined 1

#endif
