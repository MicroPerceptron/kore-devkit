/* SPDX-License-Identifier: MIT */
/* A timeout is a wakeup with the mutex reacquired. */
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <time.h>

static uint64_t observed;

static void *record(void *unused) {
    (void)unused;
    observed = kore_thread_identity();
    return NULL;
}

int main(void) {
    pthread_t worker;
    uint64_t main_id = kore_thread_identity();
    if (!main_id || pthread_create(&worker, NULL, record, NULL))
        return 1;
    uint64_t expected = kore_thread_handle_identity(worker);
    if (pthread_join(worker, NULL) || observed != expected || !observed || main_id == observed)
        return 2;

    struct timespec now;
    if (clock_gettime(-1, &now) != -1 || errno != EINVAL)
        return 3;
    if (clock_gettime(CLOCK_MONOTONIC, &now))
        return 4;
    uint64_t deadline = (uint64_t)now.tv_sec * 1000000000 + now.tv_nsec + 1000000;
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
    pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
    if (pthread_mutex_lock(&mutex))
        return 5;
    int result;
    do {
        result = kore_thread_cond_wait_until(&cond, &mutex, deadline);
    } while (!result);
    if (result != KORE_THREAD_ETIMEDOUT || pthread_mutex_unlock(&mutex))
        return 6;
    if (pthread_cond_destroy(&cond) || pthread_mutex_destroy(&mutex))
        return 7;
    puts("thread identity and deadline passed");
    return 0;
}
