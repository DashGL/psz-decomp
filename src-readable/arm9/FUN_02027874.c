// FUN_02027874 - readable. matched: src/arm9/FUN_02027874.c
/* Tear down a SOCL socket's pipes and queued UDP packets, unregister it, and free its memory. */
#include "psz_nns_arm_v4.h"

void SOCLi_FreeSocket(SoclSocket4 *sock)
{
    OSIntrMode irq_state;
    s32 stream_mode;

    if (!sock)
        return;
    sock->state_flags = 0;
    stream_mode = 1;
    if (sock->flag_mode != SOCL_MODE_TCP && sock->flag_mode != SOCL_MODE_SSL)
        stream_mode = 0;
    if (stream_mode) {
        SOCLi_DrainAndJoinPipe(NNS4_PTR(sock->send_pipe));
        SOCLi_DrainAndJoinPipe(sock->recv_pipe);
    } else if (sock->flag_mode == SOCL_MODE_UDP) {
        SoclUdpNode4 *node = sock->recv_pipe->udp_head;

        while (node) {
            SoclUdpNode4 *next_node = node->next;

            g_SoclConfig4->free_fn(node);
            node = next_node;
        }
        sock->recv_pipe->udp_queued_bytes = 0;
        sock->recv_pipe->udp_tail = 0;
        sock->recv_pipe->udp_head = 0;
        OS_WakeupThread4(sock->recv_pipe->udp_wait_queue);
        SOCLi_DrainAndJoinPipe(sock->recv_pipe);
    } else if (sock->flag_mode == SOCL_MODE_SEND_ONLY)
        SOCLi_DrainAndJoinPipe(NNS4_PTR(sock->send_pipe));
    irq_state = OS_DisableInterrupts();
    SOCLi_SocketUnregister4(sock);
    SOCLi_SocketUnregisterTrash4(sock);
    g_SoclConfig4->free_fn(sock);
    OS_RestoreInterrupts(irq_state);
}
