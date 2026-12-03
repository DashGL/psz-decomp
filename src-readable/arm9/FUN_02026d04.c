// FUN_02026d04 - readable. matched: src/arm9/FUN_02026d04.c
/* Dequeue or peek the next buffered UDP datagram from a SOCL recv pipe under IRQ lock. */
#include "psz_nns_arm_v4.h"

s32 SOCLi_ReadUdpQueue(SoclSocket4 *sock, void *dst_buf, s32 max_len, u16 *out_port, u32 *out_ip, s32 block_flag)
{
    SoclRecvPipe4 *recv_pipe = sock->recv_pipe;
    SoclUdpNode4 *dgram = NNS4_VOLATILE_PTR(SoclUdpNode4, recv_pipe->udp_head);
    OSIntrMode irq_state = OS_DisableInterrupts();
    s32 read_len;

    while (!(dgram = NNS4_VOLATILE_PTR(SoclUdpNode4, recv_pipe->udp_head))) {
        if (!(block_flag & SOCL_BLOCK_FLAG_WAIT)) {
            read_len = SOCL_ERR_EAGAIN_V4;
            break;
        }
        OS_SleepThread4(recv_pipe->udp_wait_queue);
        if (SOCL_SocketIsInvalid4(sock) || !nns4_socl_check_open_plain(sock)) {
            read_len = SOCL_ERR_ENOTCONN;
            break;
        }
    }
    if (dgram) {
        if (max_len > dgram->len)
            max_len = dgram->len;
        MI_CpuCopy8(dgram->data, dst_buf, max_len);
        if (out_port)
            *out_port = dgram->remote_port;
        if (out_ip)
            *out_ip = dgram->remote_ip;
        read_len = dgram->len;
        if (!recv_pipe->peek_mode) {
            NNS4_VOLATILE_PTR(SoclUdpNode4, recv_pipe->udp_head) = dgram->next;
            if (!dgram->next)
                recv_pipe->udp_tail = 0;
            g_SoclConfig4->free_fn(dgram);
            recv_pipe->udp_queued_bytes -= read_len;
        }
    }
    OS_RestoreInterrupts(irq_state);
    return read_len;
}
