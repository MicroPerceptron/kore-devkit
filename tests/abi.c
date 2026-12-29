/* SPDX-License-Identifier: MPL-2.0 */
#ifdef __cplusplus
#define ABI_ASSERT static_assert
#define ABI_ALIGNOF alignof
#else
#define ABI_ASSERT _Static_assert
#define ABI_ALIGNOF _Alignof
#endif

#include <dlfcn.h>
ABI_ASSERT(KORE_AT_LIBS == -200, "dlfcn.h alone supplies the library view");

#include <arpa/inet.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <kore/accel.h>
#include <kore/audio.h>
#include <kore/gpu.h>
#include <kore/npu.h>
#include <kore/program.h>
#include <kore/tls.h>
#include <kore/vio_accel.h>
#include <kore/vio_sound.h>
#include <kore/vlm.h>
#include <math.h>
#include <netdb.h>
#include <poll.h>
#include <pthread.h>
#include <spawn.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define SIZE(T, n) ABI_ASSERT(sizeof(T) == (n), #T)
#define FIELD(T, f, n) ABI_ASSERT(offsetof(T, f) == (n), #T "." #f)
ABI_ASSERT(WCHAR_MIN < WCHAR_MAX && WINT_MIN < WINT_MAX, "wide limits");
SIZE(void *, 8);
SIZE(size_t, 8);
SIZE(ssize_t, 8);
SIZE(off_t, 8);
SIZE(struct timeval, 16);
SIZE(struct pollfd, 8);
SIZE(struct sockaddr, 16);
SIZE(struct sockaddr_in, 16);
SIZE(struct addrinfo, 48);
FIELD(struct addrinfo, ai_addr, 24);
SIZE(pthread_t, 8);
ABI_ASSERT(ESRCH == KORE_THREAD_ESRCH && EDEADLK == KORE_THREAD_EDEADLK &&
               ECANCELED == KORE_THREAD_ECANCELED, "thread errors");
ABI_ASSERT(ENODEV == 19, "descriptor without mapping support");
SIZE(pid_t, 4);
SIZE(sigset_t, 128);
SIZE(posix_spawnattr_t, 336);
SIZE(posix_spawn_file_actions_t, 80);
ABI_ASSERT(ABI_ALIGNOF(posix_spawnattr_t) == 8 &&
               ABI_ALIGNOF(posix_spawn_file_actions_t) == 8, "spawn alignment");
ABI_ASSERT(E2BIG == 7 && ECHILD == 10, "spawn errors");
ABI_ASSERT(WIFEXITED(42 << 8) && WEXITSTATUS(42 << 8) == 42, "normal exit");
ABI_ASSERT(WIFSIGNALED(9) && WTERMSIG(9) == 9 && !WIFEXITED(9), "termination");

ABI_ASSERT(KORE_ABI_VERSION == 2, "check entry stride before updating");
SIZE(KoreFsEntry, 88);
SIZE(KoreFsCompletion, 80);
FIELD(KoreFsCompletion, count, 32);
SIZE(KoreFdInfo, 16);
SIZE(KoreVioRegisters, KORE_VIO_REGISTERS_BYTES);
FIELD(KoreVioRegisters, config, 256);
ABI_ASSERT(KORE_VIO_ID_ACCEL == KORE_ACCEL_DEVICE_ID, "accelerator model");
ABI_ASSERT(KORE_VIO_ID_SOUND == KORE_SOUND_DEVICE_ID, "sound model");
ABI_ASSERT(KORE_SOUND_FORMAT_S16LE == KORE_AUDIO_FORMAT_S16LE, "PCM format");
SIZE(KoreAudioStatus, 4);
SIZE(KoreAudioEndpointShape, 52);
FIELD(KoreAudioEndpointShape, name, 36);
SIZE(KoreAudioCommand, 8);
SIZE(KoreAudioClock, 24);
SIZE(KoreNpuBinding, 24);
SIZE(KoreTlsStatus, 4);
SIZE(KoreVlmStatus, 4);
SIZE(KoreVlmImage, 24);
FIELD(KoreVlmImage, rgb, 8);
SIZE(KoreVlmEvent, 96);
FIELD(KoreVlmEvent, text, 16);
FIELD(KoreVlmEvent, arguments, 32);
FIELD(KoreVlmEvent, usage, 56);
FIELD(KoreVlmEvent, timing, 72);

ABI_ASSERT(AT_FDCWD == -100 && KORE_AT_HELD == -101 && KORE_AT_LIBS == -200,
               "directory selectors");
ABI_ASSERT(EXDEV == 18 && ESTALE == 116, "filesystem errors");
ABI_ASSERT(RTLD_LAZY == 1 && RTLD_NOW == 2 && RTLD_LOCAL == 0 &&
               RTLD_GLOBAL == 0x100 && RTLD_NODELETE == 0x1000, "loader flags");
ABI_ASSERT(S_ISREG(S_IFREG | 0644) && !S_ISREG(S_IFDIR), "file kind");
SIZE(struct dirent, 280);
FIELD(struct dirent, d_ino, 0);
FIELD(struct dirent, d_off, 8);
FIELD(struct dirent, d_reclen, 16);
FIELD(struct dirent, d_type, 18);
FIELD(struct dirent, d_name, 19);
SIZE(struct timespec, 16);
FIELD(struct timespec, tv_nsec, 8);
SIZE(mode_t, 4);
SIZE(ino_t, 8);
FIELD(struct stat, st_ino, 8);
FIELD(struct stat, st_size, 48);
FIELD(struct stat, st_blksize, 56);
FIELD(struct stat, st_blocks, 64);
FIELD(struct stat, st_mtim, 88);
FIELD(struct stat, st_ctim, 104);
#if defined(__x86_64__)
SIZE(struct stat, 144);
SIZE(nlink_t, 8);
SIZE(blksize_t, 8);
FIELD(struct stat, st_mode, 24);
FIELD(struct stat, st_nlink, 16);
FIELD(struct stat, st_uid, 28);
FIELD(struct stat, st_rdev, 40);
#else
SIZE(struct stat, 128);
SIZE(nlink_t, 4);
SIZE(blksize_t, 4);
FIELD(struct stat, st_mode, 16);
FIELD(struct stat, st_nlink, 20);
FIELD(struct stat, st_uid, 24);
FIELD(struct stat, st_rdev, 32);
#endif
#if defined(__aarch64__)
ABI_ASSERT(O_DIRECTORY == 040000 && O_NOFOLLOW == 0100000, "Arm flags");
#else
ABI_ASSERT(O_DIRECTORY == 0200000 && O_NOFOLLOW == 0400000, "x86 and RV flags");
#endif

SIZE(KoreAccelBinding, 24);
SIZE(KoreAccelStatus, 4);
SIZE(KoreAccelInfo, 64);
FIELD(KoreAccelInfo, capabilities, 32);
SIZE(KoreGpuLaunch, 40);
FIELD(KoreGpuLaunch, timeout_ns, 32);
SIZE(KoreDispatch, 8);
SIZE(pthread_mutex_t, 4);
SIZE(pthread_cond_t, 4);
SIZE(pthread_rwlock_t, 4);
SIZE(pthread_barrier_t, 8);
ABI_ASSERT(KORE_ACCEL_GPU != KORE_ACCEL_NPU, "device selection");
ABI_ASSERT(KORE_ACCEL_QUARANTINED == KORE_NPU_STATUS_QUARANTINED, "shared arena");
