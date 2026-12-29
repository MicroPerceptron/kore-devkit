/* SPDX-License-Identifier: MIT */
#include <pthread.h>

static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static unsigned count;

static void *increment(void *unused)
{
    (void)unused;
    if (pthread_mutex_lock(&mutex))
        return &count;
    ++count;
    return pthread_mutex_unlock(&mutex) ? &count : NULL;
}

int main(void)
{
    pthread_t worker;
    void *result;
    if (pthread_create(&worker, NULL, increment, NULL))
        return 1;
    void *local = increment(NULL);
    if (pthread_join(worker, &result))
        return 1;
    return local || result || count != 2 || pthread_mutex_destroy(&mutex);
}
