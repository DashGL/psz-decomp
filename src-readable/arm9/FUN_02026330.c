// FUN_02026330 - readable. matched: src/arm9/FUN_02026330.c
/* Carve recv/send pipe threads and CPS buffers out of a newly allocated SOCL socket block. */
#include "psz_nns_arm_v4.h"

u8 *SOCLi_InitSocketPipes(SoclSocket4 *sock, const SoclSocketParam4 *sock_cfg)
{
    u8 *arena = NNS4_U8_PTR(sock) + SOCL_SOCKET_BASE_SIZE;

    sock->flag_mode = sock_cfg->flag_mode;
    sock->flag_block = sock_cfg->flag_block;
    if (sock_cfg->rcv_buf_size) {
        SoclRecvPipe4 *recv_pipe = NNS4_PTR(arena);

        sock->recv_pipe = recv_pipe;
        recv_pipe->consume_min = sock_cfg->consume_min;
        arena = SOCLi_InitPipeThread4(arena + SOCL_RECV_PIPE_SIZE, recv_pipe, &sock_cfg->recv_thread);
        arena = SOCLi_CarveBuffer4(arena, sock->cps_rcvbuf_desc, sock_cfg->rcv_buf_size);
        arena = SOCLi_CarveBuffer4(arena, sock->cps_rcvlin_desc, sock_cfg->rcv_lin_size);
        recv_pipe->udp_max_bytes = sock_cfg->udp_queue_max;
        recv_pipe->udp_wait_queue[1] = 0;
        recv_pipe->udp_wait_queue[0] = 0;
    }
    if (sock_cfg->snd_buf_size) {
        SoclSendPipe4 *send_pipe = NNS4_PTR(arena);

        sock->send_pipe = send_pipe;
        send_pipe->owner_socket = sock;
        arena = SOCLi_InitPipeThread4(arena + SOCL_SEND_PIPE_SIZE, send_pipe, &sock_cfg->send_thread);
        arena = SOCLi_CarveBuffer4(arena, &sock->cps_sndbuf_size, sock_cfg->snd_buf_size);
        arena = SOCLi_CarveBuffer4(arena, sock->cps_sndlin_desc, sock_cfg->snd_lin_size);
        arena = SOCLi_CarveBuffer4(arena, &send_pipe->wrt_buf_size, sock_cfg->snd_wrt_size);
        send_pipe->wait_queue[1] = 0;
        send_pipe->wait_queue[0] = 0;
    } else
        sock->send_pipe = g_SoclDhcpSocket4->send_pipe;
    return arena;
}
