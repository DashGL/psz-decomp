// FUN_02026a5c - readable. matched: src/arm9/FUN_02026a5c.c
/* Inspect unread data in a socket's CPS receive buffer and output peer ports, IP, and byte count. */
#include "psz_nns_arm_v3.h"

u8 *SOCLi_PeekRecvBuffer(SoclSocket3 *sock, u32 *out_remaining, u16 *out_local_port, u16 *out_remote_port, u32 *out_remote_ip)
{
    SoclCommandPipe *recv_pipe = sock->recv_pipe;
    CpsSoc *cps_soc = recv_pipe->cps_soc;
    u32 consumed = recv_pipe->consumed;
    s32 avail = NNS3_S32(NNS3_U32(cps_soc->rcvbuf_len) - consumed);

    if (avail >= 0) {
        *out_local_port = cps_soc->local_port;
        *out_remote_port = cps_soc->remote_port;
        *out_remote_ip = cps_soc->remote_ip;
        *out_remaining = NNS3_U32(avail);
        if (!avail && cps_soc->state != CPS_TCP_STATE_ESTABLISHED)
            return 0;
    } else {
        *out_remaining = ~0u;
        return 0;
    }
    return cps_soc->rcvbuf_data + consumed;
}
