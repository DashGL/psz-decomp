// FUN_02026954 - readable. matched: src/arm9/FUN_02026954.c
/* Copy available bytes from a SOCL socket's CPS recv buffer without blocking under IRQ lock. */
#include "psz_nns_arm_v4.h"

s32 SOCLi_ReadNoBlock(SoclSocket4 *sock, void *dst_buf, s32 max_len, u16 *out_port, u32 *out_ip)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    s32 avail_bytes;
    u32 peer_ip;
    u16 bound_port, peer_port;
    void *src_ptr = SOCLi_PeekRecvBuffer4(sock, &avail_bytes, &bound_port, &peer_port, &peer_ip);
    s32 copied;

    if (src_ptr) {
        s32 consume_len = avail_bytes;

        if (!consume_len)
            copied = SOCL_ERR_EAGAIN_V4;
        else {
            SoclRecvPipe4 *recv_pipe;

            if (max_len > consume_len)
                max_len = consume_len;
            if (nns4_socl_is_stream_inline(sock))
                consume_len = max_len;
            MI_CpuCopy8(src_ptr, dst_buf, max_len);
            recv_pipe = sock->recv_pipe;
            if (!recv_pipe->peek_mode)
                recv_pipe->consumed += consume_len;
            copied = consume_len;
        }
    } else {
        copied = NNS4_SOCL_EOF_OR_EINVAL(avail_bytes);
        sock->state_flags &= ~SOCL_FLAG_CONN_MASK;
    }
    if (copied >= 0) {
        if (out_port && out_ip) {
            *out_port = peer_port;
            *out_ip = peer_ip;
        }
        if (!sock->local_port)
            sock->local_port = bound_port;
    }
    OS_RestoreInterrupts(irq_state);
    return copied;
}
