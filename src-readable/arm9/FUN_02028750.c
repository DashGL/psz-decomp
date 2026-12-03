// FUN_02028750 - readable. matched: src/arm9/FUN_02028750.c
/* Poll an array of socket descriptors until at least one is ready or timeout_ticks expires. */
#include "psz_nns_arm_v3.h"

s32 SOC_Poll(SocPollFd *fds, u32 nfds, s64 timeout_ticks)
{
    SocPollFd *entry;
    u32 idx;
    s32 ready;
    s32 has_timeout = (timeout_ticks != -1LL);

    for (;;) {
        ready = 0;
        entry = fds;
        for (idx = 0; idx < nfds; idx++) {
            s32 mask = entry->events | SOC_POLL_ERR_EVENTS;
            s32 revents = mask & SOCL_GetStatus(entry->fd);
            entry->revents = NNS3_S16(revents);
            if (revents)
                ready++;
            entry++;
        }
        if (ready > 0 || (has_timeout && timeout_ticks <= 0))
            break;
        OS_Sleep(1);
        timeout_ticks -= SOC_POLL_TICK_STEP;
    }
    return ready;
}
