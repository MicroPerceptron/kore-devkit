/* SPDX-License-Identifier: MIT */
#include <float.h>
#include <stdatomic.h>
#include <stdio.h>

_Static_assert(FLT_RADIX == 2 && FLT_MANT_DIG == 24 && DBL_MANT_DIG == 53,
               "expected binary32 and binary64");
_Static_assert(LDBL_MANT_DIG >= DBL_MANT_DIG && DBL_DECIMAL_DIG >= 17,
               "floating-point limits");
_Static_assert(ATOMIC_INT_LOCK_FREE == 2, "need lock-free int");

int main(void)
{
    atomic_flag lock = ATOMIC_FLAG_INIT;
    atomic_uint count;
    atomic_init(&count, 1);
    if (atomic_flag_test_and_set_explicit(&lock, memory_order_acquire))
        return 1;
    unsigned expected = 0;
    if (atomic_compare_exchange_strong(&count, &expected, 3) || expected != 1)
        return 2;
    if (!atomic_compare_exchange_strong_explicit(&count, &expected, 3,
                                                  memory_order_acq_rel, memory_order_relaxed))
        return 3;
    if (atomic_fetch_add(&count, 2) != 3 || atomic_load(&count) != 5)
        return 4;
    atomic_flag_clear_explicit(&lock, memory_order_release);
    puts("C11 atomics and float limits passed");
    return 0;
}
