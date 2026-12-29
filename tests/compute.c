/* SPDX-License-Identifier: MPL-2.0 */
/* Run on a matching Kore image with a worker and parkable threads. */
#include <errno.h>
#include <math.h>
#include <pthread.h>
#include <stdlib.h>

static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t changed = PTHREAD_COND_INITIALIZER;
static pthread_barrier_t barrier;
static int ready, cleaned, worker_leader;

static void check(int result)
{
    if (result)
        abort();
}

static void unlock(void *unused)
{
    (void)unused;
    /* The founder already unlocked and no third thread uses this mutex. */
    if (pthread_mutex_trylock(&mutex) != EBUSY)
        abort();
    cleaned = 1;
    check(pthread_mutex_unlock(&mutex));
}

static int rendezvous(void)
{
    int result = pthread_barrier_wait(&barrier);
    if (result == PTHREAD_BARRIER_SERIAL_THREAD)
        return 1;
    check(result);
    return 0;
}

static void *worker(void *unused)
{
    (void)unused;
    worker_leader = rendezvous();
    check(pthread_mutex_lock(&mutex));
    pthread_cleanup_push(unlock, NULL);
    ready = 1;
    check(pthread_cond_signal(&changed));
    for (;;)
        check(pthread_cond_wait(&changed, &mutex));
    pthread_cleanup_pop(1);
    return NULL;
}

int main(void)
{
    volatile float tiny = 0x1p-149f;
    volatile double input = 12.0;
    int exponent = 0;
    if (fpclassify(tiny) != FP_SUBNORMAL || !signbit(-0.0) ||
        !isnan(NAN) || !isinf(INFINITY) ||
        frexp(input, &exponent) != 0.75 || exponent != 4 ||
        hypot(5.0, input) != 13.0)
        return 1;

    pthread_t thread;
    void *result;
    check(pthread_barrier_init(&barrier, NULL, 2));
    check(pthread_create(&thread, NULL, worker, NULL));
    int leader = rendezvous();
    check(pthread_mutex_lock(&mutex));
    while (!ready)
        check(pthread_cond_wait(&changed, &mutex));
    /* Holding the mutex after ready proves the worker has released it. */
    check(pthread_cancel(thread));
    check(pthread_mutex_unlock(&mutex));
    check(pthread_join(thread, &result));
    check(pthread_barrier_destroy(&barrier));
    check(pthread_cond_destroy(&changed));
    check(pthread_mutex_destroy(&mutex));
    return result != PTHREAD_CANCELED || !cleaned || leader + worker_leader != 1;
}
