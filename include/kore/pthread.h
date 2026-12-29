/* SPDX-License-Identifier: MPL-2.0 */
/* Generated thread aliases; default attributes only, not a complete POSIX API. */
#ifndef KORE_PTHREAD_H
#define KORE_PTHREAD_H
#include "../kore.h"
typedef struct KoreThread *pthread_t;
typedef struct KoreThreadAttr pthread_attr_t;
typedef KoreThreadMutex pthread_mutex_t;
typedef struct KoreThreadMutexAttr pthread_mutexattr_t;
#define PTHREAD_MUTEX_INITIALIZER {0}
typedef KoreThreadCond pthread_cond_t;
typedef struct KoreThreadCondAttr pthread_condattr_t;
#define PTHREAD_COND_INITIALIZER {0}
typedef KoreThreadRwlock pthread_rwlock_t;
typedef struct KoreThreadRwlockAttr pthread_rwlockattr_t;
#define PTHREAD_RWLOCK_INITIALIZER {0}
typedef KoreThreadBarrier pthread_barrier_t;
typedef struct KoreThreadBarrierAttr pthread_barrierattr_t;
#define PTHREAD_BARRIER_SERIAL_THREAD KORE_THREAD_BARRIER_SERIAL_THREAD
#define pthread_create kore_thread_create
#define pthread_join kore_thread_join
#define pthread_detach kore_thread_detach
#define pthread_cancel kore_thread_cancel
#define pthread_key_create kore_thread_key_create
#define pthread_key_delete kore_thread_key_delete
#define pthread_setspecific kore_thread_setspecific
#define pthread_getspecific kore_thread_getspecific
#define pthread_setcancelstate kore_thread_setcancelstate
#define pthread_setcanceltype kore_thread_setcanceltype
#define pthread_testcancel kore_thread_testcancel
#define pthread_exit kore_thread_exit
#define pthread_barrier_destroy kore_thread_barrier_destroy
#define pthread_barrier_init kore_thread_barrier_init
#define pthread_barrier_wait kore_thread_barrier_wait
#define pthread_cond_broadcast kore_thread_cond_broadcast
#define pthread_cond_destroy kore_thread_cond_destroy
#define pthread_cond_init kore_thread_cond_init
#define pthread_cond_signal kore_thread_cond_signal
#define pthread_cond_wait kore_thread_cond_wait
#define pthread_mutex_destroy kore_thread_mutex_destroy
#define pthread_mutex_init kore_thread_mutex_init
#define pthread_mutex_lock kore_thread_mutex_lock
#define pthread_mutex_trylock kore_thread_mutex_trylock
#define pthread_mutex_unlock kore_thread_mutex_unlock
#define pthread_rwlock_destroy kore_thread_rwlock_destroy
#define pthread_rwlock_init kore_thread_rwlock_init
#define pthread_rwlock_rdlock kore_thread_rwlock_rdlock
#define pthread_rwlock_tryrdlock kore_thread_rwlock_tryrdlock
#define pthread_rwlock_trywrlock kore_thread_rwlock_trywrlock
#define pthread_rwlock_unlock kore_thread_rwlock_unlock
#define pthread_rwlock_wrlock kore_thread_rwlock_wrlock
typedef KoreThreadKey pthread_key_t;
#define PTHREAD_CANCEL_ENABLE KORE_THREAD_CANCEL_ENABLE
#define PTHREAD_CANCEL_DISABLE KORE_THREAD_CANCEL_DISABLE
#define PTHREAD_CANCEL_DEFERRED KORE_THREAD_CANCEL_DEFERRED
#define PTHREAD_CANCEL_ASYNCHRONOUS KORE_THREAD_CANCEL_ASYNCHRONOUS
#define PTHREAD_DESTRUCTOR_ITERATIONS KORE_THREAD_DESTRUCTOR_ITERATIONS
#define PTHREAD_KEYS_MAX KORE_THREAD_KEYS_MAX
#define PTHREAD_CANCELED (kore_thread_canceled())
#define pthread_cleanup_push(routine, argument) do { KoreThreadCleanup _kore_cleanup; kore_thread_cleanup_push(&_kore_cleanup, (routine), (argument));
#define pthread_cleanup_pop(execute) kore_thread_cleanup_pop(&_kore_cleanup, (execute)); } while (0)
#endif
