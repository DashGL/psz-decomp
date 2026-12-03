// FUN_02026288 - readable. matched: src/arm9/FUN_02026288.c
/* Compute total aligned memory bytes required for a SOCL socket and its recv/send pipes. */
#include "psz_nns_arm_v3.h"

s32 SOCLi_CalcSocketSize(const SoclSocketParam *sock_spec)
{
    s32 total = SOCL_SOCKET_STRUCT_SIZE;

    if (sock_spec->rcv_buf_size) {
        total += SOCL_RECV_PIPE_STRUCT_SIZE;
        total += SOCLi_RoundUp4(sock_spec->rcv_buf_size);
        total += SOCLi_RoundUp4(sock_spec->rcv_lin_size);
        total += SOCLi_CalcPipeThreadSize(&sock_spec->recv_thread);
    }
    if (sock_spec->snd_buf_size) {
        total += SOCL_SEND_PIPE_STRUCT_SIZE;
        total += SOCLi_RoundUp4(sock_spec->snd_buf_size);
        total += SOCLi_RoundUp4(sock_spec->snd_lin_size);
        total += SOCLi_RoundUp4(sock_spec->snd_wrt_size);
        total += SOCLi_CalcPipeThreadSize(&sock_spec->send_thread);
    }
    return total;
}
