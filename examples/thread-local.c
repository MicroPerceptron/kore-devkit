/* SPDX-License-Identifier: MIT */
/* Build on x86-64 Kore with the TCC runtime that supports emulated TLS. */
#include <pthread.h>
#include <stdio.h>
#include <stdint.h>

struct state { unsigned first, second; };
static _Thread_local struct state local = {7, 9};
static unsigned shared;

static unsigned tick(void)
{
    static _Thread_local unsigned calls;
    return ++calls;
}

static void *worker(void *parent)
{
    if (parent == &local || local.first != 7 || local.second != 9 || tick() != 1)
        return parent;
    local.first = 42;
    unsigned expected = 1;
    if (__atomic_compare_exchange_n(&shared, &expected, 5, 0,
                                    __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE) || expected != 3)
        return parent;
    if (!__atomic_compare_exchange_n(&shared, &expected, local.first, 0,
                                     __ATOMIC_RELEASE, __ATOMIC_RELAXED))
        return parent;
    return tick() == 2 ? NULL : parent;
}

int main(void)
{
    unsigned value = 3;
    __atomic_store_n(&shared, value++, __ATOMIC_RELEASE);
    if (value != 4 || tick() != 1)
        return 1;
    local.first = 13;
    pthread_t thread;
    void *result;
    if (pthread_create(&thread, NULL, worker, &local) || pthread_join(thread, &result) || result)
        return 2;
    if (local.first != 13 || tick() != 2 || __atomic_load_n(&shared, __ATOMIC_ACQUIRE) != 42)
        return 3;
    if (__atomic_exchange_n(&shared, 0, __ATOMIC_SEQ_CST) != 42)
        return 4;
    puts("C thread-local storage and atomics passed");
    return 0;
}
