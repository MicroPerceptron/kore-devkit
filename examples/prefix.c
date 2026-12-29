/* SPDX-License-Identifier: MIT */
#include <kore/program.h>
#include <stdio.h>
#include <string.h>

struct prefix {
    const char *path;
    uint8_t bytes[256];
    size_t count;
    KoreStatus status;
};

static void step(KoreFsContext *ctx, const KoreFsCompletion *done, void *user)
{
    struct prefix *p = user;
    if (done->status != KORE_STATUS_OK) {
        p->status = done->status;
        return;
    }
    switch (done->operation) {
    case KORE_OP_START:
        p->status = kore_fs_open(ctx, (const uint8_t *)p->path, strlen(p->path), KORE_FS_READ);
        break;
    case KORE_OP_OPEN:
        p->status = kore_fs_read(ctx, done->handle, 0, sizeof p->bytes);
        break;
    case KORE_OP_READ:
        p->status = kore_fs_read_data(ctx, p->bytes, sizeof p->bytes);
        if (p->status == KORE_STATUS_OK)
            p->count = done->count;
        /* Queue nothing. The session closes its views. */
        return;
    default:
        p->status = KORE_STATUS_INVALID_ARGUMENT;
        return;
    }
    /* Only the read completion can set success. A refusal ends the session. */
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return 2;
    struct prefix p = { .path = argv[1], .status = KORE_STATUS_REFUSED };
    KoreFsError error;
    KoreStatus run = kore_fs_run(step, &p, &error);
    if (run != KORE_STATUS_OK || p.status != KORE_STATUS_OK) {
        fprintf(stderr, "session %u, operation %u\n", (unsigned)run, (unsigned)p.status);
        return 1;
    }
    return fwrite(p.bytes, 1, p.count, stdout) != p.count;
}
