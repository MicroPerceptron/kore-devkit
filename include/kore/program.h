/* SPDX-License-Identifier: MPL-2.0 */
/* libkore.so: what an independent C program on Kore adds to kore.h. Link with -lkore. */

#ifndef KORE_PROGRAM_H
#define KORE_PROGRAM_H

#pragma once

/* Declarations from libkore (cbindgen 0.29.4). See docs/availability.md. */

#include "../kore.h"
#include <kore/gpu.h>
#include <kore/npu.h>

/**
 * The stack `main` runs on: a guarded strip of the task's stack window,
 * committed whole when the program starts. A frame deeper than this faults
 * on the guard page below it, as a stack overflow does.
 *
 * The size of the strip `tcc`, a large C program whose depth its input
 * decides, measured its need under Kore's runtime at and runs in; ISO C's
 * own guarantee of 127 nested blocks (C11 §5.2.4.1) needs a small part of
 * it. Larger strips come out of the 16 MiB window the program's SPMD gangs
 * share, and would be committed at every launch.
 */
#define KORE_MAIN_STACK_BYTES (1 << 20)

/**
 * `KoreFdInfo.kind`: the memory supply the program's allocator grows
 * on. `mmap` answers a fresh, zeroed region of it.
 */
#define KORE_FD_MEMORY 1

/**
 * `KoreFdInfo.kind`: a virtual device (`<kore/vio_accel.h>` or `<kore/vio_sound.h>`). `mmap` answers
 * its register block and memory to lend it, `read` its interrupt, and
 * `write` rings its doorbell.
 */
#define KORE_FD_DEVICE 2

/**
 * `KoreFdInfo.access`: the capability may be read.
 */
#define KORE_FD_READ (1 << 0)

/**
 * `KoreFdInfo.access`: the capability may be written.
 */
#define KORE_FD_WRITE (1 << 1)

/**
 * Bytes in a virtual device's register block: one page.
 */
#define KORE_VIO_REGISTERS_BYTES 4096

/**
 * `mmap` offset on a virtual device's descriptor: the register block
 * (`KoreVioRegisters`).
 */
#define KORE_VIO_MAP_REGISTERS 0

/**
 * `mmap` offset on a virtual device's descriptor: fresh, zeroed memory the
 * driver owns and lends the device. A device address is an offset into it.
 * The device takes a loan only in its reset state, so map it before the
 * first status write.
 */
#define KORE_VIO_MAP_MEMORY 4096

/**
 * `KoreVioRegisters.magic`: `"kvdv"`, a Kore virtual device.
 */
#define KORE_VIO_MAGIC 1986295403

/**
 * `KoreVioRegisters.version`: this layout.
 */
#define KORE_VIO_VERSION 1

/**
 * `KoreVioRegisters.vendor_id`: `"kore"`, a device Kore hosts.
 */
#define KORE_VIO_VENDOR_KORE 1701998443

/**
 * `KoreVioRegisters.device_id`: `"accl"`, the virtual accelerator, a
 * virtio-accel 1.0 device. Open `device/virtual/accel` under KORE_AT_HELD.
 */
#define KORE_VIO_ID_ACCEL 1818452833

/**
 * `KoreVioRegisters.device_id`: `"snd "`, the virtual loopback sound device.
 * Open `device/virtual/sound` under KORE_AT_HELD.
 */
#define KORE_VIO_ID_SOUND 543452787

/**
 * Status: the driver has noticed the device (Virtio 1.3 section 2.1).
 */
#define KORE_VIO_STATUS_ACKNOWLEDGE 1

/**
 * Status: the driver knows how to drive it.
 */
#define KORE_VIO_STATUS_DRIVER 2

/**
 * Status: the driver is set up and the device may serve.
 */
#define KORE_VIO_STATUS_DRIVER_OK 4

/**
 * Status: feature negotiation is complete.
 */
#define KORE_VIO_STATUS_FEATURES_OK 8

/**
 * Status, written by the device: it cannot go on and must be reset.
 */
#define KORE_VIO_STATUS_DEVICE_NEEDS_RESET 64

/**
 * Status: the driver has given up on the device.
 */
#define KORE_VIO_STATUS_FAILED 128

/**
 * Feature bit 32, `VIRTIO_F_VERSION_1`: every device offers it and a
 * driver must accept it. Written out, because the header carries this
 * expression as it stands and `1 << 32` is not a 64-bit value in C.
 */
#define KORE_VIO_F_VERSION_1 4294967296

/**
 * Bytes between the last register and the device configuration.
 */
#define KORE_VIO_RESERVED_BYTES 168

/**
 * Bytes of the device configuration area, to the end of the block.
 */
#define KORE_VIO_CONFIG_AREA_BYTES 3840

/* openat: launch-held capabilities such as "memory", "device/virtual/accel"
 * and "device/virtual/sound".
 * Pass only an access mode. This selector is not a filesystem directory. */
#define KORE_AT_HELD (-101)

/* dlopenat: the system library directory. Requires the loader API in
 * <dlfcn.h>. Pass a single library name, without a directory prefix. */
#define KORE_AT_LIBS (-200)

/* getenvat, setenvat, unsetenvat: the directory this launch was lent under
 * the name `env`. See <stdlib.h>. openat accepts it with the path "." only. */
#define KORE_AT_ENV (-201)

/**
 * The longest redirect chain a request may ask to follow.
 */
#define KORE_HTTP_MAX_REDIRECTS 50

/**
 * The longest timeout a request may set, in milliseconds (one hour).
 */
#define KORE_HTTP_MAX_TIMEOUT_MS 3600000

/**
 * The largest trust bundle accepted, as `kore-tls` accepts it.
 */
#define KORE_HTTP_ROOTS_BYTES (1024 * 1024)

/**
 * The result of one capability-scoped IPv4 echo request.
 */
enum KoreNetStatus
#if defined(__cplusplus) || __STDC_VERSION__ >= 202311L
  : uint32_t
#endif // defined(__cplusplus) || __STDC_VERSION__ >= 202311L
 {
  KORE_NET_STATUS_OK = 0,
  KORE_NET_STATUS_INVALID_ARGUMENT = 1,
  KORE_NET_STATUS_UNAVAILABLE = 2,
  KORE_NET_STATUS_NO_ADDRESS = 3,
  KORE_NET_STATUS_TIMEOUT = 4,
  KORE_NET_STATUS_UNREACHABLE = 5,
  KORE_NET_STATUS_RESOURCE = 6,
  KORE_NET_STATUS_INDETERMINATE = 7,
};
#ifndef __cplusplus
#if __STDC_VERSION__ >= 202311L
typedef enum KoreNetStatus KoreNetStatus;
#else
typedef uint32_t KoreNetStatus;
#endif // __STDC_VERSION__ >= 202311L
#endif // __cplusplus

/**
 * What a `kore_http_*` call answered.
 */
enum KoreHttpStatus
#if defined(__cplusplus) || __STDC_VERSION__ >= 202311L
  : uint32_t
#endif // defined(__cplusplus) || __STDC_VERSION__ >= 202311L
 {
  /**
   * Done.
   */
  KORE_HTTP_STATUS_OK = 0,
  /**
   * A null handle or pointer, a string that is not UTF-8, or a value out
   * of range. Nothing changed.
   */
  KORE_HTTP_STATUS_INVALID_ARGUMENT = 1,
  /**
   * The URL (or a redirect's `Location`) is not an `http` or `https` URL
   * this client can fetch.
   */
  KORE_HTTP_STATUS_URL = 2,
  /**
   * A header name or value, or the method, is malformed.
   */
  KORE_HTTP_STATUS_INVALID_HEADER = 3,
  /**
   * No network: the launch carries no network face, or the call was not
   * made on the main thread of a Kore program.
   */
  KORE_HTTP_STATUS_UNAVAILABLE = 4,
  /**
   * The host's name did not resolve.
   */
  KORE_HTTP_STATUS_RESOLVE = 5,
  /**
   * The connection was refused or could not be made.
   */
  KORE_HTTP_STATUS_CONNECT = 6,
  /**
   * A connect, read or write passed the request's timeout.
   */
  KORE_HTTP_STATUS_TIMEOUT = 7,
  /**
   * The connection failed after it was made.
   */
  KORE_HTTP_STATUS_CONNECTION = 8,
  /**
   * An `https` URL with no trust anchors set.
   */
  KORE_HTTP_STATUS_NO_TRUST = 9,
  /**
   * An `https` URL, and this `libkore.so` was built without TLS.
   */
  KORE_HTTP_STATUS_NO_TLS = 10,
  /**
   * The trust anchors are not a PEM bundle of certificates.
   */
  KORE_HTTP_STATUS_TRUST = 11,
  /**
   * The server's certificate did not verify.
   */
  KORE_HTTP_STATUS_CERTIFICATE = 12,
  /**
   * The wall clock is unreadable, so certificates cannot be checked.
   */
  KORE_HTTP_STATUS_CLOCK = 13,
  /**
   * TLS failed.
   */
  KORE_HTTP_STATUS_TLS = 14,
  /**
   * The server's reply broke HTTP/1.1.
   */
  KORE_HTTP_STATUS_PROTOCOL = 15,
  /**
   * More redirects than the request allows.
   */
  KORE_HTTP_STATUS_TOO_MANY_REDIRECTS = 16,
  /**
   * The connection ended before the response did.
   */
  KORE_HTTP_STATUS_TRUNCATED = 17,
  /**
   * No header of that name, or no header at that index.
   */
  KORE_HTTP_STATUS_NOT_FOUND = 18,
};
#ifndef __cplusplus
#if __STDC_VERSION__ >= 202311L
typedef enum KoreHttpStatus KoreHttpStatus;
#else
typedef uint32_t KoreHttpStatus;
#endif // __STDC_VERSION__ >= 202311L
#endif // __cplusplus

/**
 * A request being built: method, URL, headers, body and how to send it.
 */
typedef struct KoreHttpRequest KoreHttpRequest;

/**
 * A response: its status, headers and final URL, and its body to read.
 */
typedef struct KoreHttpResponse KoreHttpResponse;

/**
 * What a descriptor names, as the calling thread holds it
 * (`kore_fd_describe`).
 */
typedef struct KoreFdInfo {
  /**
   * What kind of capability it is: `KORE_FD_MEMORY` or `KORE_FD_DEVICE`.
   */
  uint32_t kind;
  /**
   * What the capability's own rights permit this thread, as
   * `KORE_FD_READ | KORE_FD_WRITE` bits: the rights it was founded with,
   * which the access `openat` asked for can only narrow.
   */
  uint32_t access;
  /**
   * For `KORE_FD_MEMORY`, the supply's whole length in bytes: what the
   * allocator and every mapping share, not what is still free. For
   * `KORE_FD_DEVICE`, the register block's length.
   */
  uint64_t length;
} KoreFdInfo;

/**
 * The register block of a Kore virtual device: what `mmap` at
 * `KORE_VIO_MAP_REGISTERS` answers, declared `volatile` by a driver.
 *
 * Every word is little-endian and has one writer. A driver never writes a
 * device register, and what it writes to its own the device reads once, at
 * the step that uses it, when the driver rings the doorbell (a `write` of
 * one 32-bit word to the descriptor). The device answers by raising an
 * interrupt: it increments `interrupts`, and a `read` of one 32-bit word
 * from the descriptor returns once the count has moved.
 *
 * Bringing the device up is Virtio 1.3 section 3.1.1 over these registers,
 * with the memory lent first (`KORE_VIO_MAP_MEMORY`). A device just opened
 * is in its reset state, both status words zero; one that is not is reset
 * first, by writing 0 to `driver_status` and ringing. Then write
 * `ACKNOWLEDGE | DRIVER` and ring; write the accepted features, add
 * `FEATURES_OK`, ring, and check `device_status` carries it; lay the queue
 * out in the lent memory, write `queue_num`, the three addresses and
 * `queue_ready`; add `DRIVER_OK` and ring. A new value of `driver_status`
 * is always answered with an interrupt, and a step the device refused is
 * one its `device_status` does not carry. The value the device last saw
 * announces nothing and is not answered, so a driver waits only for what
 * it asked.
 */
typedef struct KoreVioRegisters {
  /**
   * Device: `KORE_VIO_MAGIC`.
   */
  uint32_t magic;
  /**
   * Device: `KORE_VIO_VERSION`.
   */
  uint32_t version;
  /**
   * Device: which model this is (`KORE_VIO_ID_ACCEL` or `KORE_VIO_ID_SOUND`).
   */
  uint32_t device_id;
  /**
   * Device: `KORE_VIO_VENDOR_KORE`.
   */
  uint32_t vendor_id;
  /**
   * Device: the features it offers.
   */
  uint64_t device_features;
  /**
   * Driver: the features it accepts, a subset of the offer.
   */
  uint64_t driver_features;
  /**
   * Driver: the status it has reached (`KORE_VIO_STATUS_*`).
   */
  uint32_t driver_status;
  /**
   * Device: the status it has accepted, and its own
   * `KORE_VIO_STATUS_DEVICE_NEEDS_RESET`.
   */
  uint32_t device_status;
  /**
   * Device: the largest queue it takes.
   */
  uint32_t queue_num_max;
  /**
   * Driver: the queue's size, a power of two between the longest chain
   * the device takes (its configuration says how long) and
   * `queue_num_max`.
   */
  uint32_t queue_num;
  /**
   * Driver: nonzero once the queue's size and addresses are written.
   */
  uint32_t queue_ready;
  /**
   * Device: changes whenever the configuration area does.
   */
  uint32_t config_generation;
  /**
   * Driver: the descriptor table's device address.
   */
  uint64_t queue_desc;
  /**
   * Driver: the available ring's device address.
   */
  uint64_t queue_driver;
  /**
   * Driver: the used ring's device address.
   */
  uint64_t queue_device;
  /**
   * Device: bytes of device configuration in `config`.
   */
  uint32_t config_bytes;
  /**
   * Device: interrupts raised, wrapping.
   */
  uint32_t interrupts;
  /**
   * Unused.
   */
  uint8_t reserved[KORE_VIO_RESERVED_BYTES];
  /**
   * Device: the device configuration.
   */
  uint8_t config[KORE_VIO_CONFIG_AREA_BYTES];
} KoreVioRegisters;

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

/**
 * Run `step` as this program's filesystem session, through the filesystem
 * face its launch carried, rooted where it was launched (its working
 * directory). The callbacks and their pointers obey `KoreFsStep`'s contract:
 * each callback runs on the program's host thread, as on any native
 * executor, while the caller waits, so a callback must not depend on the
 * caller's thread-local state.
 *
 * Returns `KORE_STATUS_OK` once the callback program ended and every view it
 * left open closed. `KORE_STATUS_QUARANTINED`: a reply was lost or
 * uncertain, and no session can run again in this program.
 * `KORE_STATUS_REFUSED`: a close was refused (`*error` names why, and the
 * view stays open), the launch carried no filesystem face
 * (`KORE_FS_ERROR_UNSUPPORTED`), or the caller is not the thread `main` runs
 * on, which alone waits for the host. `KORE_STATUS_CAPACITY`: the native
 * owner could not be formed. `KORE_STATUS_INVALID_ARGUMENT`: `step` is null.
 * `*error` is written whenever `error` is not null.
 *
 * # Safety
 * `step` obeys `KoreFsStep`'s pointer, serialization and no-unwind contract;
 * `user` remains valid, and the callbacks' alone, until this returns. `error`
 * is null or valid for one aligned write.
 */
KoreStatus kore_fs_run(KoreFsStep step, void *user, KoreFsError *error);

/**
 * Where the file `object` is: its path from where this program was launched,
 * for `openat(AT_FDCWD, ...)`, with a zero byte after it. An object's number
 * is what the person's choice comes as (`kore/window.h`), and what follows
 * `--object`, in hexadecimal, when a file is opened with a program. It grants
 * nothing: a program finds only what it could have opened by name.
 *
 * Returns `KORE_STATUS_OK` with the path written.
 * `KORE_STATUS_INVALID_ARGUMENT`: `path` is null. `KORE_STATUS_STALE_HANDLE`:
 * this program reaches no such file, or no longer. `KORE_STATUS_CAPACITY`:
 * the path and its zero byte need more than `room`. `KORE_STATUS_REFUSED`:
 * the launch carried no filesystem, or it did not answer. A refusal may leave
 * part of a path. Any thread may call.
 *
 * # Safety
 * `path` is null or writable for `room` bytes.
 */
KoreStatus kore_fs_locate(uint64_t object, char *path, size_t room);

/**
 * Describe a capability opened with openat(KORE_AT_HELD, name, mode).
 * Use fstat for a file or directory. This call changes no rights.
 *
 * Capabilities are held per thread, so the answer is the calling thread's:
 * the same descriptor may describe a capability on the thread that opened
 * it and be refused on one founded without it.
 *
 * Returns `KORE_STATUS_OK` with `*out` written.
 * `KORE_STATUS_INVALID_ARGUMENT`: `out` is null. `KORE_STATUS_STALE_HANDLE`:
 * `fd` is not a held capability descriptor. `KORE_STATUS_REFUSED`: the
 * calling thread holds no such capability, or this is not a Kore program.
 * A refusal leaves `*out` unchanged.
 *
 * # Safety
 * `out` is null or valid for one aligned write.
 */
KoreStatus kore_fd_describe(int fd, struct KoreFdInfo *out);

/**
 * Send one ICMP echo to an IPv4 address as four big-endian octets (e.g. `0x0a000202`). Call from the
 * program's main thread. The launch must have a network face and a memory face.
 * The 1–60000 ms deadline includes address resolution. `rtt_us` is written
 * only on success. An indeterminate result retires this process's probe face.
 *
 * # Safety
 * `rtt_us` is null or valid for one aligned write of a `uint64_t`.
 */
KoreNetStatus kore_net_ping_ipv4(uint32_t address,
                                 uint32_t timeout_ms,
                                 uint64_t *rtt_us);

/**
 * Start a request: `method` (e.g. `"GET"`) and `url`, both NUL-terminated.
 * A URL without a scheme is `http://`. Follows up to 10 redirects, with no
 * timeout, until told otherwise. On success `*request` is the new handle,
 * to free with `kore_http_request_free`.
 *
 * # Safety
 * `method` and `url` are null or NUL-terminated strings; `request` is null
 * or valid for one pointer write.
 */
KoreHttpStatus kore_http_request_new(const char *method,
                                     const char *url,
                                     struct KoreHttpRequest **request);

/**
 * Add the header `name: value` (NUL-terminated). `Host`, `User-Agent`,
 * `Accept`, `Content-Length` and `Connection` replace the defaults.
 *
 * # Safety
 * `request` is null or a live handle; `name` and `value` are null or
 * NUL-terminated strings.
 */
KoreHttpStatus kore_http_request_header(struct KoreHttpRequest *request,
                                        const char *name,
                                        const char *value);

/**
 * Set the body: `len` bytes copied from `body` (null with `len` 0 sets an
 * empty body, sent with `Content-Length: 0`).
 *
 * # Safety
 * `request` is null or a live handle; a nonempty `body` is readable for
 * `len` bytes.
 */
KoreHttpStatus kore_http_request_body(struct KoreHttpRequest *request,
                                      const uint8_t *body,
                                      size_t len);

/**
 * Follow at most `max_redirects` redirects (0 returns a redirect as it
 * came), up to `KORE_HTTP_MAX_REDIRECTS`.
 *
 * # Safety
 * `request` is null or a live handle.
 */
KoreHttpStatus kore_http_request_redirects(struct KoreHttpRequest *request, uint32_t max_redirects);

/**
 * Bound the connect, and then every read and write, by `timeout_ms`
 * (0: no bound), up to `KORE_HTTP_MAX_TIMEOUT_MS`.
 *
 * # Safety
 * `request` is null or a live handle.
 */
KoreHttpStatus kore_http_request_timeout(struct KoreHttpRequest *request, uint32_t timeout_ms);

/**
 * Trust the certificates of a PEM bundle for HTTPS (copied; at most
 * `KORE_HTTP_ROOTS_BYTES`), e.g. `shared/ssl/ca-certificates.crt` read
 * whole. It is checked when an `https` URL is sent.
 *
 * # Safety
 * `request` is null or a live handle; `pem` is readable for `len` bytes.
 */
KoreHttpStatus kore_http_request_roots(struct KoreHttpRequest *request,
                                       const uint8_t *pem,
                                       size_t len);

/**
 * Free a request. Null is ignored.
 *
 * # Safety
 * `request` is null or a live handle, not used again.
 */
void kore_http_request_free(struct KoreHttpRequest *request);

/**
 * Send `request` and read the response's head, following redirects as it
 * allows. On success `*response` is the final response, its body ready to
 * read, to free with `kore_http_response_free`. Blocks the calling
 * (main) thread until the head arrives or the request fails.
 *
 * # Safety
 * `request` is null or a live handle; `response` is null or valid for one
 * pointer write.
 */
KoreHttpStatus kore_http_send(const struct KoreHttpRequest *request,
                              struct KoreHttpResponse **response);

/**
 * The response's status code (e.g. 200), or 0 for a null handle.
 *
 * # Safety
 * `response` is null or a live handle.
 */
uint32_t kore_http_response_status(const struct KoreHttpResponse *response);

/**
 * The value of the first header named `name` (NUL-terminated, any case):
 * `*value` and `*len` point into the response, valid until it is freed,
 * and are not NUL-terminated. `KORE_HTTP_STATUS_NOT_FOUND` when absent.
 *
 * # Safety
 * `response` is null or a live handle; `name` is null or NUL-terminated;
 * `value` and `len` are null or valid for one write each.
 */
KoreHttpStatus kore_http_response_header(const struct KoreHttpResponse *response,
                                         const char *name,
                                         const uint8_t **value,
                                         size_t *len);

/**
 * The header at `index` (0 first), as received: name and value pointers
 * into the response, valid until it is freed, not NUL-terminated.
 * `KORE_HTTP_STATUS_NOT_FOUND` past the last.
 *
 * # Safety
 * `response` is null or a live handle; the four outputs are null or valid
 * for one write each.
 */
KoreHttpStatus kore_http_response_header_at(const struct KoreHttpResponse *response,
                                            size_t index,
                                            const uint8_t **name,
                                            size_t *name_len,
                                            const uint8_t **value,
                                            size_t *value_len);

/**
 * The URL that answered, after redirects: a pointer into the response,
 * valid until it is freed, not NUL-terminated.
 *
 * # Safety
 * `response` is null or a live handle; `url` and `len` are null or valid
 * for one write each.
 */
KoreHttpStatus kore_http_response_url(const struct KoreHttpResponse *response,
                                      const uint8_t **url,
                                      size_t *len);

/**
 * Read up to `len` body bytes into `buf`: `*read` is how many, 0 once the
 * body has ended. Blocks until some arrive. A body cut short is
 * `KORE_HTTP_STATUS_TRUNCATED`.
 *
 * # Safety
 * `response` is null or a live handle; a nonempty `buf` is writable for
 * `len` bytes; `read` is null or valid for one write.
 */
KoreHttpStatus kore_http_response_read(struct KoreHttpResponse *response,
                                       uint8_t *buf,
                                       size_t len,
                                       size_t *read);

/**
 * Free a response, closing its connection. Null is ignored.
 *
 * # Safety
 * `response` is null or a live handle, not used again.
 */
void kore_http_response_free(struct KoreHttpResponse *response);

/**
 * A status in words: a static NUL-terminated string.
 */
const char *kore_http_status_text(KoreHttpStatus status);

/**
 * Lend a guarded stack to a synchronous fiber on the calling thread.
 * The callback receives the 16-byte-aligned top of at least `bytes` usable
 * bytes, plus the caller's context. The stack stays mapped until the
 * callback returns. The callback supplies the architecture's stack switch.
 * Returns REFUSED when the process cannot map the requested strip.
 *
 * # Safety
 * The callback must restore the original stack before returning, must not
 * unwind or retain any reference into the strip, and must honor the ABI
 * and guard page of the calling architecture. `user` must be valid for it.
 */
KoreStatus kore_with_guarded_stack(size_t bytes, void (*step)(void*, void*), void *user);

/**
 * Allocate from the program heap, allowing the host to grow it on a miss.
 * Call from main with a nonzero size and power-of-two alignment. Only a
 * process with a memory face (for example a shell loan of +heap) can grow
 * beyond its initial backing. Adopted leases remain charged to the process.
 * Returns null on invalid arguments, absent host or allocation failure.
 * Release a successful allocation with kore_alloc_free.
 */
void *kore_program_alloc(size_t size, size_t alignment);

#ifdef __cplusplus
}  // extern "C"
#endif  // __cplusplus

#endif  /* KORE_PROGRAM_H */
