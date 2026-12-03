// FUN_02026e48 - readable. matched: src/arm9/FUN_02026e48.c
/* Allocate and append a received UDP datagram node onto the SOCL recv pipe under IRQ lock. */
#include "psz_nns_arm_v4.h"

s32 SOCLi_UdpRecvCallback(const void *src_buf, u32 byte_len, SoclSocket4 *sock)
{
    SoclRecvPipe4 *recv_pipe = sock->recv_pipe;
    SoclUdpNode4 *dgram;
    OSIntrMode irq_state = OS_DisableInterrupts();

    if (recv_pipe->udp_max_bytes >= recv_pipe->udp_queued_bytes + byte_len) {
        dgram = g_SoclConfig4->alloc_fn(byte_len + SOCL_UDP_NODE_HDR_SIZE);
        if (dgram) {
            recv_pipe->udp_queued_bytes += byte_len;
            dgram->next = 0;
            dgram->len = byte_len;
            dgram->remote_port = sock->cps_remote_port;
            dgram->remote_ip = sock->cps_remote_ip;
            MI_CpuCopy8(src_buf, dgram->data, byte_len);
            if (NNS4_VOLATILE_PTR(SoclUdpNode4, recv_pipe->udp_tail))
                NNS4_VOLATILE_PTR(SoclUdpNode4, recv_pipe->udp_tail)->next = dgram;
            NNS4_VOLATILE_PTR(SoclUdpNode4, recv_pipe->udp_tail) = dgram;
            if (!NNS4_VOLATILE_PTR(SoclUdpNode4, recv_pipe->udp_head))
                NNS4_VOLATILE_PTR(SoclUdpNode4, recv_pipe->udp_head) = dgram;
        } else
            g_SoclUdpDropStats.alloc_fail_count += 1;
    } else
        g_SoclUdpDropStats.overflow_count += 1;
    if (!sock->local_port)
        sock->local_port = sock->cps_local_port;
    sock->cps_remote_port = sock->cps_remote_port_bound;
    sock->cps_remote_ip = sock->cps_remote_ip_bound;
    OS_WakeupThread4(recv_pipe->udp_wait_queue);
    OS_RestoreInterrupts(irq_state);
    return 1;
}
