// FUN_02026844 - readable. matched: src/arm9/FUN_02026844.c
/* Read from a UDP or stream SOCL socket, temporarily enabling peek mode when requested. */
#include "psz_nns_arm_v4.h"

s32 SOCLi_ReadFromCore(SoclSocket4 *sock, void *dst_buf, s32 max_len, u16 *out_port, u32 *out_ip, s32 block_flag, s32 flags)
{
    SoclRecvPipe4 *recv_pipe = sock->recv_pipe;
    s8 prev_peek;
    s32 use_peek = NNS4_SOCL_PEEK_FLAG(flags, recv_pipe);
    s32 bytes_read;

    if (use_peek) {
        prev_peek = recv_pipe->peek_mode;
        recv_pipe->peek_mode = 1;
    }
    if (sock->flag_mode == SOCL_MODE_UDP)
        bytes_read = SOCLi_ReadUdpQueue(sock, dst_buf, max_len, out_port, out_ip, block_flag);
    else {
        bytes_read = SOCL_ReadFrom4(sock, dst_buf, max_len, out_port, out_ip, block_flag);
        if (bytes_read >= 0)
            SOCLi_ConsumeBuffer4(sock);
    }
    if (use_peek)
        recv_pipe->peek_mode = prev_peek;
    return bytes_read;
}
