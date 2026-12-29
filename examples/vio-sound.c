/* SPDX-License-Identifier: MIT */
/* Play a short test pattern into the virtual device's loopback input.
 * One outstanding command, one shared page, no audio service required. */
#include <fcntl.h>
#include <kore/program.h>
#include <kore/vio_sound.h>
#include <poll.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

enum { PAGE = 4096, SLOTS = 8, FRAMES = 8, NEXT = 1, WRITABLE = 2 };

struct descriptor {
    uint64_t address;
    uint32_t length;
    uint16_t flags, next;
};

struct completion {
    uint32_t head, bytes;
};

/* The split queue uses offsets from the beginning of this loan. */
struct page {
    struct descriptor descriptors[SLOTS];
    uint16_t avail_flags, available, heads[SLOTS], used_event;
    struct {
        uint16_t flags, index;
        struct completion ring[SLOTS];
        uint16_t avail_event;
    } used;
    struct kore_sound_request request;
    uint32_t output[FRAMES];
    struct kore_sound_response response;
    uint32_t input[FRAMES + 1];
};

_Static_assert(sizeof(struct page) <= PAGE, "queue and samples fit");
_Static_assert(offsetof(struct page, output) == offsetof(struct page, request) +
               sizeof(struct kore_sound_request), "contiguous output");
_Static_assert(offsetof(struct page, input) == offsetof(struct page, response) +
               sizeof(struct kore_sound_response), "contiguous input");

static int ring(int fd)
{
    uint32_t word = 0;
    struct pollfd p = {fd, POLLIN, 0};
    return write(fd, &word, sizeof word) == sizeof word &&
           poll(&p, 1, 5000) == 1 && (p.revents & POLLIN) &&
           read(fd, &word, sizeof word) == sizeof word;
}

static int step(int fd, volatile KoreVioRegisters *r, uint32_t status)
{
    r->driver_status = status;
    return ring(fd) && r->device_status == status;
}

static int command(int fd, struct page *q, uint32_t op, uint32_t stream, uint64_t position)
{
    uint16_t sent = q->available;
    uint16_t next = (uint16_t)(sent + 1);
    size_t outgoing = op == KORE_SOUND_OP_WRITE ? sizeof q->output : 0;
    size_t incoming = op == KORE_SOUND_OP_READ ? sizeof q->input : 0;

    q->request = (struct kore_sound_request){op, stream, position};
    q->descriptors[0] = (struct descriptor){
        offsetof(struct page, request), sizeof q->request + outgoing, NEXT, 1};
    q->descriptors[1] = (struct descriptor){
        offsetof(struct page, response), sizeof q->response + incoming, WRITABLE, 0};
    q->heads[sent % SLOTS] = 0;
    /* The doorbell wakes the device. The indices publish the data. */
    __atomic_store_n(&q->available, next, __ATOMIC_RELEASE);
    if (!ring(fd) || __atomic_load_n(&q->used.index, __ATOMIC_ACQUIRE) != next)
        return 0;
    struct completion done = q->used.ring[sent % SLOTS];
    if (done.head != 0 || done.bytes < sizeof q->response ||
        done.bytes > sizeof q->response + incoming || q->response.status != KORE_SOUND_STATUS_OK)
        return 0;
    if (incoming)
        return q->response.frames <= FRAMES + 1 &&
               done.bytes == sizeof q->response + q->response.frames * KORE_SOUND_FRAME_BYTES;
    return !outgoing || q->response.frames == FRAMES;
}

static int loopback(int fd, volatile KoreVioRegisters *r, struct page *q)
{
    uint32_t status = KORE_VIO_STATUS_ACKNOWLEDGE | KORE_VIO_STATUS_DRIVER;
    if (!step(fd, r, status) || !(r->device_features & KORE_VIO_F_VERSION_1))
        return 0;
    r->driver_features = KORE_VIO_F_VERSION_1;
    status |= KORE_VIO_STATUS_FEATURES_OK;
    if (!step(fd, r, status))
        return 0;
    r->queue_num = SLOTS;
    r->queue_desc = offsetof(struct page, descriptors);
    r->queue_driver = offsetof(struct page, avail_flags);
    r->queue_device = offsetof(struct page, used);
    r->queue_ready = 1;
    if (!step(fd, r, status | KORE_VIO_STATUS_DRIVER_OK))
        return 0;

    if (!command(fd, q, KORE_SOUND_OP_START, KORE_SOUND_STREAM_INPUT, 0))
        return 0;
    uint64_t start = q->response.at_ns;
    if (!command(fd, q, KORE_SOUND_OP_START, KORE_SOUND_STREAM_OUTPUT, 0))
        return 0;
    /* Each START rounds down on the same frame clock. The first output
     * frame therefore falls at offset or offset + 1 on the input. */
    uint64_t delta = q->response.at_ns - start;
    if (delta > UINT64_MAX / KORE_SOUND_RATE)
        return 0;
    uint64_t offset = delta * KORE_SOUND_RATE / 1000000000;
    /* Two milliseconds allow 96 frames at 48 kHz. Confirm on the device clock. */
    if (poll(NULL, 0, 2) != 0 ||
        !command(fd, q, KORE_SOUND_OP_POSITION, KORE_SOUND_STREAM_OUTPUT, 0) ||
        q->response.position < FRAMES + 1)
        return 0;
    for (unsigned i = 0; i < FRAMES; ++i)
        q->output[i] = (i + 1) * 0x00010002u;
    if (!command(fd, q, KORE_SOUND_OP_WRITE, KORE_SOUND_STREAM_OUTPUT, 0) ||
        !command(fd, q, KORE_SOUND_OP_READ, KORE_SOUND_STREAM_INPUT, offset))
        return 0;
    /* The input stops at the last frame actually supplied to the output. */
    uint32_t n = q->response.frames;
    return n >= FRAMES && n <= FRAMES + 1 &&
           !memcmp(q->input + (n - FRAMES), q->output, sizeof q->output) &&
           command(fd, q, KORE_SOUND_OP_STOP, KORE_SOUND_STREAM_OUTPUT, 0) &&
           command(fd, q, KORE_SOUND_OP_STOP, KORE_SOUND_STREAM_INPUT, 0);
}

int main(void)
{
    int fd = openat(KORE_AT_HELD, "device/virtual/sound", O_RDWR);
    if (fd < 0) {
        fputs("cannot open device/virtual/sound, check the virtual-device loan\n", stderr);
        return 1;
    }
    volatile KoreVioRegisters *r = mmap(NULL, KORE_VIO_REGISTERS_BYTES, PROT_READ | PROT_WRITE,
                                        MAP_SHARED, fd, KORE_VIO_MAP_REGISTERS);
    struct page *q = MAP_FAILED;
    int ok = 0;
    const struct kore_sound_config expected = {
        KORE_SOUND_VERSION, 2, KORE_SOUND_RATE, KORE_SOUND_CHANNELS,
        KORE_SOUND_FORMAT_S16LE, KORE_SOUND_HISTORY_FRAMES, 0, 0};
    if (r == MAP_FAILED || r->magic != KORE_VIO_MAGIC || r->version != KORE_VIO_VERSION ||
        r->vendor_id != KORE_VIO_VENDOR_KORE || r->device_id != KORE_SOUND_DEVICE_ID ||
        r->queue_num_max < SLOTS || r->config_bytes != sizeof expected)
        goto out;
    for (size_t i = 0; i < sizeof expected; ++i)
        if (r->config[i] != ((const unsigned char *)&expected)[i])
            goto out;
    if ((r->driver_status || r->device_status) && !step(fd, r, 0))
        goto out;
    q = mmap(NULL, PAGE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, KORE_VIO_MAP_MEMORY);
    if (q != MAP_FAILED)
        ok = loopback(fd, r, q);
out:
    if (close(fd) != 0)
        return 1;
    if (q != MAP_FAILED && munmap(q, PAGE) != 0)
        ok = 0;
    if (r != MAP_FAILED && munmap((void *)r, KORE_VIO_REGISTERS_BYTES) != 0)
        ok = 0;
    puts(ok ? "VIO sound loopback passed" : "VIO sound loopback failed");
    return !ok;
}
