// FUN_02027e80 - readable. matched: src/arm9/FUN_02027e80.c
/* Return the number of unread bytes currently buffered in a socket's receive pipe. */
#include <psz_nns_arm_v2.h>

u32 SOCL_GetRecvBufferLength(SoclSocket *sock)
{
    SoclRecvPipe *pipe = sock->recv_pipe;
    u32 avail = 0;

    if (pipe) {
        s32 mode = sock->flag_mode;
        if (mode == SOCL_FLAGMODE_UDP) {
            SoclRecvBuf *dgram = pipe->udp_head;
            if (dgram)
                avail = dgram->data_len;
        } else if (mode == SOCL_FLAGMODE_TCP || mode == SOCL_FLAGMODE_SSL)
            avail = sock->cps_recv_len - pipe->consumed;
    }
    return avail;
}
