# C API index

Follow a header link for the exact declaration, types and constants.
Common patterns are in [Core](core.md),
[POSIX](posix.md), [Parallel work and math](compute.md), [Inference](vlm.md) and [Devices](devices.md).
The [Zig module](zig.md) exposes these declarations under `kore.abi`.
See [Availability](availability.md) before selecting an optional library.

## SDK version

### [`<kore/sdk.h>`](../include/kore/sdk.h)

`KORE_SDK_VERSION_MAJOR`, `KORE_SDK_VERSION_MINOR`, `KORE_SDK_VERSION_PATCH`
and `KORE_SDK_VERSION_STRING` identify these headers. See [releases](releases.md).

## Core and application services

### [`<kore.h>`](../include/kore.h)

- **Filesystem**  `kore_fs_open()`, `kore_fs_create()`, `kore_fs_read()`, `kore_fs_write()`, `kore_fs_read_data()`, `kore_fs_stat()`, `kore_fs_resize()`, `kore_fs_sync()`, `kore_fs_close()`, `kore_fs_list()`, `kore_fs_unlink()`, `kore_fs_entry()`
- **Graph edges**  `kore_dag_detach()`, `kore_dag_link()`
- **Allocation**  `kore_alloc_malloc()`, `kore_alloc_calloc()`, `kore_alloc_aligned()`, `kore_alloc_realloc()`, `kore_alloc_free()`, `kore_alloc_hash_allocator()`
- **Futex**  `kore_futex_available()`, `kore_futex_wait()`, `kore_futex_wake()`, `kore_futex_wake_all()`
- **Hash tables**  `kore_hash_table_create()`, `kore_hash_table_destroy()`, `kore_hash_table_len()`, `kore_hash_table_reserve()`, `kore_hash_table_insert()`, `kore_hash_table_find()`, `kore_hash_table_remove()`, `kore_hash_table_clear()`, `kore_hash_table_visit()`, `kore_hash_table_create_default()`
- **Heap budget**  `kore_memory_heap_budget()`, `kore_memory_launch_heap_bytes()`
- **Parallel dispatch**  `kore_spmd_dispatch()`, `kore_spmd_dispatch_at()`, `kore_spmd_width()`, `kore_spmd_reduce()`, `kore_spmd_reduce_at()`
- **Resident workers**  `kore_spmd_region_create()`, `kore_spmd_region_submit()`, `kore_spmd_region_poll()`, `kore_spmd_region_wait()`, `kore_spmd_region_destroy()`
- **Mutexes**  `kore_thread_mutex_init()`, `kore_thread_mutex_destroy()`, `kore_thread_mutex_lock()`, `kore_thread_mutex_trylock()`, `kore_thread_mutex_unlock()`
- **Condition variables**  `kore_thread_cond_wait()`, `kore_thread_cond_wait_until()`, `kore_thread_cond_init()`, `kore_thread_cond_destroy()`, `kore_thread_cond_signal()`, `kore_thread_cond_broadcast()`
- **Reader/writer locks**  `kore_thread_rwlock_init()`, `kore_thread_rwlock_destroy()`, `kore_thread_rwlock_rdlock()`, `kore_thread_rwlock_tryrdlock()`, `kore_thread_rwlock_wrlock()`, `kore_thread_rwlock_trywrlock()`, `kore_thread_rwlock_unlock()`
- **Barriers**  `kore_thread_barrier_init()`, `kore_thread_barrier_wait()`, `kore_thread_barrier_destroy()`
- **Threads**  `kore_thread_identity()`, `kore_thread_handle_identity()`, `kore_thread_run()`, `kore_thread_create()`, `kore_thread_join()`, `kore_thread_detach()`, `kore_thread_cancel()`, `kore_thread_key_create()`, `kore_thread_key_delete()`, `kore_thread_setspecific()`, `kore_thread_getspecific()`, `kore_thread_atexit()`, `kore_thread_cleanup_push()`, `kore_thread_cleanup_pop()`, `kore_thread_canceled()`, `kore_thread_setcancelstate()`, `kore_thread_setcanceltype()`, `kore_thread_testcancel()`, `kore_thread_exit()`
- **Random values**  `kore_random_fill()`, `kore_random_fill_from()`, `kore_random_u64()`, `kore_random_range()`
- **Embedded tasks**  `kore_task_prepare()`, `kore_task_poll()`, `kore_task_release()`
- **Clocks and scheduling**  `kore_time_uptime()`, `kore_time_wall()`, `kore_time_sleep_for()`, `kore_time_sleep_until()`, `kore_time_yield()`

### [`<kore/program.h>`](../include/kore/program.h)

- **Native programs**  `kore_program_alloc()`, `kore_with_guarded_stack()`
- **Filesystem**  `kore_fs_run()`, `kore_fs_locate()`
- **Descriptors**  `kore_fd_describe()`
- **Network**  `kore_net_ping_ipv4()`
- **HTTP**  `kore_http_request_new()`, `kore_http_request_header()`, `kore_http_request_body()`, `kore_http_request_redirects()`, `kore_http_request_timeout()`, `kore_http_request_roots()`, `kore_http_request_free()`, `kore_http_send()`, `kore_http_response_status()`, `kore_http_response_header()`, `kore_http_response_header_at()`, `kore_http_response_url()`, `kore_http_response_read()`, `kore_http_response_free()`, `kore_http_status_text()`

### [`<kore/accel.h>`](../include/kore/accel.h)

- **Shared arena and discovery**  `kore_accel_query()`, `kore_accel_alloc()`, `kore_accel_free()`, `kore_accel_last_error()`

### [`<kore/gpu.h>`](../include/kore/gpu.h)

- **GPU**  `kore_gpu_query()`, `kore_gpu_run()`

### [`<kore/npu.h>`](../include/kore/npu.h)

- **NPU**  `kore_npu_query()`, `kore_npu_alloc()`, `kore_npu_free()`, `kore_npu_run()`, `kore_npu_last_error()`

### [`<kore/window.h>`](../include/kore/window.h)

- **Window**  `kore_window_open()`, `kore_window_next()`, `kore_window_wake()`, `kore_window_frame()`, `kore_window_present()`, `kore_window_request_close()`, `kore_window_close()`
- **Pointer, keys and clipboard**  `kore_window_cursor()`, `kore_window_open_secure()`, `kore_window_copy()`, `kore_window_paste()`, `kore_window_menu()`
- **Files a person chooses, drags or opens**  `kore_window_pick()`, `kore_window_accept_drops()`, `kore_window_files()`, `kore_window_drag()`, `kore_window_open_file()`
- **Journal**  `kore_window_notify()`
- **The desktop's look**  `kore_window_look()`
- **For Kore's own desktop programs**  `kore_window_desktop()`, `kore_window_set_desktop()`, `kore_window_set_pointer()`, `kore_window_set_assistant()`, `kore_window_cloud()`, `kore_window_set_cloud()`, `kore_window_set_cloud_models()`, `kore_window_set_calendar()`, `kore_window_set_wallpaper()`, `kore_window_claim_pick()`, `kore_window_answer_pick()`, `kore_window_dock()`, `kore_window_dock_area()`, `kore_window_dock_do()`, `kore_window_dock_show()`, `kore_window_dock_trash()`, `kore_window_dock_picture()`, `kore_window_assist()`, `kore_window_assist_told()`, `kore_window_view()`, `kore_window_calendar()`, `kore_window_offer()`. Kore refuses these to any other program.

### [`<kore/files.h>`](../include/kore/files.h)

What a window that shows files asks beyond POSIX.

`kore_files_list()`, `kore_files_follow()`, `kore_files_unfollow()`, `kore_files_homes()`, `kore_files_version()`, `kore_files_replace()`.

Remove into the trash, put back or remove for good: `kore_files_trash()`, `kore_files_trashed()`, `kore_files_put_back()`, `kore_files_remove()`.

### [`<kore/terminal.h>`](../include/kore/terminal.h)

The shell a terminal's window shows.

`kore_terminal_open()`, `kore_terminal_read()`, `kore_terminal_key()`, `kore_terminal_paste()`, `kore_terminal_set_line()`, `kore_terminal_choose()`, `kore_terminal_send()`, `kore_terminal_set_grid()`, `kore_terminal_close()`.

### [`<kore/machine.h>`](../include/kore/machine.h)

The computer, its storage and its clock.

`kore_machine_build()`, `kore_machine_accelerators()`, `kore_machine_devices()`, `kore_machine_storage()`, `kore_machine_clock()`.

### [`<kore/power.h>`](../include/kore/power.h)

How much of the processor's speed Kore uses.

`kore_power_level()`, `kore_power_set_level()`.

### [`<kore/wifi.h>`](../include/kore/wifi.h)

This computer's Wi-Fi.

`kore_wifi_read()`, `kore_wifi_join()`, `kore_wifi_leave()`, `kore_wifi_forget()`, `kore_wifi_set_country()`.

### [`<kore/vlm.h>`](../include/kore/vlm.h)

`kore_vlm_open()`, `kore_vlm_close()`, `kore_vlm_once()`, `kore_vlm_session_open()`, `kore_vlm_session_send()`, `kore_vlm_session_next_event()`, `kore_vlm_session_close()`, `kore_vlm_last_error()`.

### [`<kore/tls.h>`](../include/kore/tls.h)

`kore_tls_client_new()`, `kore_tls_client_step()`, `kore_tls_client_free()`, `kore_tls_random()`, `kore_tls_sha256_new()`, `kore_tls_sha256_update()`, `kore_tls_sha256_digest()`, `kore_tls_sha256_free()`.

### [`<kore/pci_names.h>`](../include/kore/pci_names.h)

`kore_pci_vendor_name()`, `kore_pci_device_name()`.

### [`<kore/vio_accel.h>`](../include/kore/vio_accel.h)

Virtual accelerator command IDs, constants and packed message layouts.

### [`<kore/vio_sound.h>`](../include/kore/vio_sound.h)

Virtual sound configuration, stream operations and packed request and response layouts.

### [`<kore/audio.h>`](../include/kore/audio.h)

The audio backend endpoint API. See [virtual sound](devices.md) for the
difference between driving a device and lending an endpoint to the mixer.

`kore_audio_endpoint_bytes()`, `kore_audio_endpoint_open()`, `kore_audio_endpoint_attach()`, `kore_audio_endpoint_withdraw()`, `kore_audio_endpoint_peek()`, `kore_audio_endpoint_command()`, `kore_audio_endpoint_publish()`, `kore_audio_endpoint_notify()`, `kore_audio_endpoint_close()`.

## C library

### [`<stdio.h>`](../include/stdio.h)

`printf()`, `fprintf()`, `sprintf()`, `snprintf()`, `vprintf()`, `vfprintf()`, `vsprintf()`, `vsnprintf()`, `fputc()`, `putc()`, `putchar()`, `fputs()`, `puts()`, `fwrite()`, `fflush()`, `fclose()`.

Output streams `stdout` and `stderr`. Move a name with `renameat()`.

### [`<stdlib.h>`](../include/stdlib.h)

`malloc()`, `calloc()`, `realloc()`, `free()`, `exit()`, `_Exit()`, `abort()`, `atexit()`, `atoi()`, `atol()`, `strtol()`, `strtoll()`, `strtoul()`, `strtoull()`, `strtod()`, `strtof()`, `qsort()`.

Variables in a directory: `getenvat()`, `setenvat()`, `unsetenvat()`, with `KORE_AT_ENV` for the lent one. See [environment variables](environment.md).

### [`<string.h>`](../include/string.h)

`memcpy()`, `memmove()`, `memset()`, `memcmp()`, `memchr()`, `strlen()`, `strcmp()`, `strncmp()`, `strcpy()`, `strncpy()`, `strncat()`, `strchr()`, `strrchr()`, `strstr()`, `strerror()`.

### [`<errno.h>`](../include/errno.h)

Thread-local `errno` and error codes. The reserved accessor behind the macro is for the compiler.

### [`<stdarg.h>`](../include/stdarg.h)

`va_list`, `va_start`, `va_arg`, `va_copy`, `va_end`.

### [`<stdatomic.h>`](../include/stdatomic.h)

C11 atomic types, ordered operations, fences and flags. Clang uses its C11
intrinsics. GCC and TCC use their compiler headers. Use lock-free widths on
the target. The SDK does not supply a separate libatomic for wider objects.
For C++ use the hosted `<atomic>` header.

### [`<stdbool.h>`](../include/stdbool.h)

`bool`, `true` and `false`.

### [`<stddef.h>`](../include/stddef.h)

`NULL`, `size_t`, `ptrdiff_t`, `wchar_t`, `max_align_t` and `offsetof`.

### [`<stdint.h>`](../include/stdint.h)

Integer types, limits and constant macros for LP64.

### [`<float.h>`](../include/float.h)

Target floating-point limits, precision, evaluation method and rounding.
Use `LDBL_*` for the target's long double format.

### [`<limits.h>`](../include/limits.h)

Integer ranges and character widths.

### [`<iso646.h>`](../include/iso646.h)

Alternative operator spellings for C.

### [`<kore/stdlib.h>`](../include/kore/stdlib.h)

Optional source aliases for `malloc`, `calloc`, `realloc` and `free`.

## POSIX subset

### [`<pthread.h>`](../include/pthread.h)

Includes the lifecycle and synchronization subset below.

### [`<kore/pthread.h>`](../include/kore/pthread.h)

Aliases for `pthread_create`, `pthread_join`, `pthread_detach`, `pthread_cancel`, `pthread_key_create`, `pthread_key_delete`, `pthread_setspecific`, `pthread_getspecific`, `pthread_setcancelstate`, `pthread_setcanceltype`, `pthread_testcancel`, `pthread_exit`, `pthread_cleanup_push`, `pthread_cleanup_pop`.

- **Mutexes**  `pthread_mutex_init`, `pthread_mutex_destroy`, `pthread_mutex_lock`, `pthread_mutex_trylock`, `pthread_mutex_unlock`
- **Condition variables**  `pthread_cond_wait`, `pthread_cond_init`, `pthread_cond_destroy`, `pthread_cond_signal`, `pthread_cond_broadcast`
- **Reader/writer locks**  `pthread_rwlock_init`, `pthread_rwlock_destroy`, `pthread_rwlock_rdlock`, `pthread_rwlock_tryrdlock`, `pthread_rwlock_wrlock`, `pthread_rwlock_trywrlock`, `pthread_rwlock_unlock`
- **Barriers**  `pthread_barrier_init`, `pthread_barrier_wait`, `pthread_barrier_destroy`

### [`<spawn.h>`](../include/spawn.h)

- **Launch**  `posix_spawn()`, `posix_spawnp()`
- **Attributes**  `posix_spawnattr_init()`, `posix_spawnattr_destroy()`, `posix_spawnattr_setflags()`, `posix_spawnattr_getflags()`, `posix_spawnattr_setpgroup()`, `posix_spawnattr_getpgroup()`, `posix_spawnattr_setsigmask()`, `posix_spawnattr_getsigmask()`, `posix_spawnattr_setsigdefault()`, `posix_spawnattr_getsigdefault()`
- **File actions**  `posix_spawn_file_actions_init()`, `posix_spawn_file_actions_destroy()`, `posix_spawn_file_actions_addopen()`, `posix_spawn_file_actions_addclose()`, `posix_spawn_file_actions_adddup2()`

### [`<sys/wait.h>`](../include/sys/wait.h)

`waitpid()`, `wait()`.

### [`<fcntl.h>`](../include/fcntl.h)

`openat()`. See [files and directory descriptors](files.md).

### [`<sys/types.h>`](../include/sys/types.h)

File, identity, time and process types for the target ABI.

### [`<sys/stat.h>`](../include/sys/stat.h)

`fstat()`, `fstatat()`, `mkdirat()`, `futimens()`, `utimensat()`.

### [`<dirent.h>`](../include/dirent.h)

`fdopendir()`, `readdir()`, `rewinddir()`, `dirfd()`, `closedir()`.

### [`<dlfcn.h>`](../include/dlfcn.h)

`dlopenat()`, `dlsym()`, `dlclose()`, `dlerror()`. See [dynamic libraries](libraries.md).

### [`<unistd.h>`](../include/unistd.h)

- **Descriptors**  `close()`, `read()`, `write()`, `pread()`, `pwrite()`, `lseek()`, `ftruncate()`, `fsync()`, `fdatasync()`
- **Paths**  `unlinkat()`, `linkat()`, `faccessat()`, `readlinkat()`

### [`<poll.h>`](../include/poll.h)

`poll()`.

### [`<sys/mman.h>`](../include/sys/mman.h)

`mmap()`, `munmap()`.

### [`<sys/socket.h>`](../include/sys/socket.h)

`socket()`, `connect()`, `send()`, `recv()`, `setsockopt()`.

### [`<time.h>`](../include/time.h)

`clock_gettime()` reads `CLOCK_MONOTONIC` (uptime) or `CLOCK_REALTIME` (wall time).
`time()` returns wall time in seconds. Neither substitutes uptime for a missing
wall clock. Both report errors with -1 and set `errno`.

Use an absolute monotonic deadline in nanoseconds with
`kore_thread_cond_wait_until`. Like the untimed wait it reacquires the mutex
before returning. Check the predicate under that mutex even after
`KORE_THREAD_ETIMEDOUT`. The process-local value from `kore_thread_identity`
is only for comparison. Zero means exhaustion. It cannot be joined or detached.
Call `kore_thread_handle_identity` on a live thread handle to obtain that same
identity before joining or detaching. The initial C thread also supports key
storage. Process exit does not run pthread key destructors for the initial thread.

### [`<sys/time.h>`](../include/sys/time.h)

`struct timeval` for socket timeouts.

### [`<netdb.h>`](../include/netdb.h)

`getaddrinfo()`, `freeaddrinfo()`, `gai_strerror()`.

### [`<netinet/in.h>`](../include/netinet/in.h)

IPv4 addresses, ports, protocol numbers and `struct sockaddr_in`.

### [`<arpa/inet.h>`](../include/arpa/inet.h)

`htons()`, `htonl()`, `ntohs()`, `ntohl()`.

### [`<math.h>`](../include/math.h)

See [Math](compute.md) for classification, constants and linkage.

- `acos()`, `acosf()`, `acosh()`, `acoshf()`, `asin()`, `asinf()`, `asinh()`, `asinhf()`
- `atan()`, `atanf()`, `atan2()`, `atan2f()`, `atanh()`, `atanhf()`, `cbrt()`, `cbrtf()`
- `ceil()`, `ceilf()`, `copysign()`, `copysignf()`, `cos()`, `cosf()`, `cosh()`, `coshf()`
- `erf()`, `erff()`, `erfc()`, `erfcf()`, `exp()`, `expf()`, `exp2()`, `exp2f()`
- `expm1()`, `expm1f()`, `fabs()`, `fabsf()`, `fdim()`, `fdimf()`, `floor()`, `floorf()`
- `fma()`, `fmaf()`, `fmax()`, `fmaxf()`, `fmin()`, `fminf()`, `fmod()`, `fmodf()`
- `frexp()`, `frexpf()`, `hypot()`, `hypotf()`, `ilogb()`, `ilogbf()`, `ldexp()`, `ldexpf()`
- `lgamma()`, `lgammaf()`, `log()`, `logf()`, `log10()`, `log10f()`, `log1p()`, `log1pf()`
- `log2()`, `log2f()`, `modf()`, `modff()`, `nextafter()`, `nextafterf()`, `pow()`, `powf()`
- `remainder()`, `remainderf()`, `remquo()`, `remquof()`, `rint()`, `rintf()`, `round()`, `roundf()`
- `scalbn()`, `scalbnf()`, `sin()`, `sinf()`, `sinh()`, `sinhf()`, `sqrt()`, `sqrtf()`
- `tan()`, `tanf()`, `tanh()`, `tanhf()`, `tgamma()`, `tgammaf()`, `trunc()`, `truncf()`
