// FUN_020c75b4 - readable. matched: src/arm9/FUN_020c75b4.c
/* Non-blocking poll on a single GameSpy socket for read, write, and error readiness. */
#include "psz_upper_v7.h"

s32 GsSocket_PollStatus(u32 sock_fd, s32 *out_read, s32 *out_write, s32 *out_err)
{
    GsPollRecord poll_rec;
    s32 ready_count;
    poll_rec.sock_fd = sock_fd;
    poll_rec.events = 0;
    if (out_read)
        poll_rec.events |= GS_POLL_EVT_READ;
    if (out_write)
        poll_rec.events |= GS_POLL_EVT_WRITE;
    poll_rec.revents = 0;
    ready_count = Soc_Poll(&poll_rec, 1, 0, 0);
    if (ready_count < 0)
        return -1;
    if (out_read) {
        if (ready_count > 0 && (poll_rec.revents & GS_POLL_RES_READ))
            *out_read = 1;
        else
            *out_read = 0;
    }
    if (out_write) {
        if (ready_count > 0 && (poll_rec.revents & GS_POLL_RES_WRITE))
            *out_write = 1;
        else
            *out_write = 0;
    }
    if (out_err) {
        if (ready_count > 0 && (poll_rec.revents & GS_POLL_RES_ERR))
            *out_err = 1;
        else
            *out_err = 0;
    }
    return ready_count;
}
