// FUN_02027390 - readable. matched: src/arm9/FUN_02027390.c
/* Drain a SOCL write command's ring segments to CPS_SocWrite and wake waiting senders. */
#include "psz_nns_arm_v4.h"

s32 SOCLi_WriteCallBack(SoclWritePacket4 *pkt)
{
    u8 *snd_buf;
    SoclSocket4 *sock = pkt->socket;
    SoclSendPipe4 *send_pipe = sock->send_pipe;
    s32 bytes_sent = 0;
    s32 hdr_off, chunk_cap;

    if (!nns4_socl_is_stream_inline(sock) || (sock->state_flags & SOCL_FLAG_CONNECTED)) {
        if (pkt->remote_ip)
            CPS_SocBind4(pkt->local_port, pkt->remote_port, pkt->remote_ip);
        snd_buf = sock->cps_sndbuf_data;
        hdr_off = NNS4_SOCL_HDR_SIZE(nns4_socl_is_stream_inline(sock));
        chunk_cap = NNS4_SOCL_IS_NOT_STREAM(sock) ? (sock->cps_sndbuf_size - hdr_off) : SOCLi_AlignSendChunkSize(sock->cps_sndbuf_size - hdr_off);
        for (;;) {
            s32 copied = SOCLi_CopyRingToLinear4(snd_buf + hdr_off, chunk_cap, pkt);
            s32 written;

            if (copied <= 0)
                break;
            written = CPS_SocWrite(snd_buf + hdr_off, copied);
            if (written <= 0) {
                if (nns4_socl_is_stream_inline(sock)) {
                    sock->state_flags &= ~SOCL_FLAG_ACTIVE_MASK;
                    sock->state_flags |= SOCL_FLAG_RESET;
                    CPS_SocShutdownWait4();
                }
                bytes_sent = SOCL_ERR_ECONNREFUSED;
                break;
            }
            bytes_sent += written;
        }
    } else
        bytes_sent = SOCL_ERR_ECONNREFUSED;
    send_pipe->wrt_read_pos = pkt->next_read_pos;
    OS_WakeupThread4(send_pipe->wait_queue);
    return bytes_sent;
}
