/* SPDX-License-Identifier: MIT */
#include <kore/vlm.h>
#include <stdio.h>

static int check(KoreVlmStatus status)
{
    if (status == KORE_VLM_STATUS_OK)
        return 1;
    char detail[256] = {0};
    kore_vlm_last_error(detail, sizeof detail);
    fprintf(stderr, "inference failed (%u) %s\n", (unsigned)status, detail);
    return 0;
}

static int reply(KoreVlmSession *session, const char *prompt, uint64_t deadline)
{
    if (!check(kore_vlm_session_send(session, prompt, NULL, 256)))
        return 1;

    uint32_t answer = 0;
    for (;;) {
        KoreVlmEvent event;
        if (!check(kore_vlm_session_next_event(session, deadline, &event)))
            return 1;
        switch (event.kind) {
        case KORE_VLM_EVENT_OPENED:
            if (event.part_kind == KORE_VLM_PART_ANSWER)
                answer = event.part;
            break;
        case KORE_VLM_EVENT_TEXT:
            if (answer && event.part == answer && event.text_len &&
                fwrite(event.text, 1, event.text_len, stdout) != event.text_len)
                return 1;
            break;
        case KORE_VLM_EVENT_CLOSED:
            if (event.part == answer)
                answer = 0;
            break;
        case KORE_VLM_EVENT_ENDED:
            if (putchar('\n') == EOF)
                return 1;
            if (event.finish == KORE_VLM_FINISH_STOP)
                return 0;
            fprintf(stderr, "turn ended early (%u)\n", event.finish);
            return 1;
        }
    }
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fputs("usage: stream PROMPT [FOLLOWUP...]\n", stderr);
        return 2;
    }
    KoreClockReading now;
    const uint64_t budget = 120000000000UL;
    if (kore_time_uptime(&now) != KORE_STATUS_OK ||
        now.error != KORE_CLOCK_ERROR_NONE || now.nanoseconds > UINT64_MAX - budget)
        return 1;
    uint64_t deadline = now.nanoseconds + budget;
    KoreVlm *model;
    if (!check(kore_vlm_open(deadline, &model)))
        return 1;

    KoreVlmSession *session;
    int failed = 1;
    if (check(kore_vlm_session_open(model, NULL, 0, 0, deadline, &session))) {
        failed = 0;
        for (int i = 1; !failed && i < argc; ++i)
            failed = reply(session, argv[i], deadline);
        if (!check(kore_vlm_session_close(session, deadline)))
            failed = 1;
    }
    if (!check(kore_vlm_close(model)))
        failed = 1;
    return failed;
}
