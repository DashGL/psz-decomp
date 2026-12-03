// FUN_02026b1c - readable. matched: src/arm9/FUN_02026b1c.c
/* Wait for unread bytes on a SOCL recv pipe, copy data out, and trigger buffer consumption. */
#include "psz_nns_arm_v4.h"

s32 SOCLi_ReadCallBack(SoclReadPacket4 *pkt)
{
    s32 avail_len;
    SoclSocket4 *sock = pkt->socket;
    void *dst_buf = pkt->dst_buf;
    SoclRecvPipe4 *recv_pipe = sock->recv_pipe;
    u16 *out_port = pkt->out_port;
    s32 already_consumed;
    u32 want_len = pkt->max_len;
    u32 *out_ip = pkt->out_ip;
    u8 *cps_data;
    s32 read_bytes;

    already_consumed = recv_pipe->consumed;
    for (;;) {
        cps_data = CPS_SocRead4(&avail_len);
        if (!cps_data || avail_len - already_consumed > 0)
            break;
        if (nns4_socl_is_stream_inline(sock) && sock->cps_state != CPS_TCP_STATE_ESTABLISHED_V4) {
            cps_data = 0;
            break;
        }
        OS_Sleep4(SOCL_READ_POLL_SLEEP_MS);
    }
    if (sock->state_flags & SOCL_FLAG_RESET)
        return SOCL_ERR_ECONNRESET;
    if (sock->flag_mode == SOCL_MODE_SSL) {
        if (!cps_data)
            return 0;
        if (want_len > NNS4_U32(avail_len))
            want_len = avail_len;
        MI_CpuCopy8(cps_data, dst_buf, want_len);
        CPS_SocConsume4(want_len);
        return want_len;
    }
    if (!cps_data)
        read_bytes = 0;
    else
        read_bytes = SOCLi_ReadNoBlock(sock, dst_buf, want_len, out_port, out_ip);
    if (read_bytes <= 0)
        return read_bytes;
    if (recv_pipe->consumed >= recv_pipe->consume_min)
        SOCLi_ConsumeBufferNow4(sock);
    return read_bytes;
}
