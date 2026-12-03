// FUN_0202721c - readable. matched: src/arm9/FUN_0202721c.c
/* Copy a chunk into the SOCL send ring buffer and submit a write command to the send pipe. */
#include "psz_nns_arm_v4.h"

s32 SOCLi_WriteBufferToPipe(SoclSocket4 *sock, const u8 *src_buf, s32 chunk_len, s32 write_pos, u16 remote_port, u32 remote_ip, s32 block_flag)
{
    SoclSendPipe4 *send_pipe = sock->send_pipe;
    SoclWritePacket4 *cmd_pkt = SOCLi_CreateCommandPacket4(NNS4_FN_PTR(SOCLi_WriteCallBack), send_pipe->owner_socket, block_flag);
    u16 prev_write_pos;
    u8 *ring_buf;
    s32 ring_size;

    if (!cmd_pkt)
        return SOCL_ERR_ENOBUFS_V4;
    if ((block_flag & SOCL_BLOCK_FLAG_WAIT) && sock->flag_mode != SOCL_MODE_UDP)
        cmd_pkt->flag_block = SOCL_SEND_BLOCK_MODE_STREAM;
    else
        cmd_pkt->flag_block = 0;
    ring_buf = send_pipe->wrt_buf_data;
    ring_size = send_pipe->wrt_buf_size;
    if (write_pos + chunk_len < ring_size) {
        cmd_pkt->seg1_ptr = ring_buf + write_pos;
        cmd_pkt->seg1_len = chunk_len;
        cmd_pkt->seg2_ptr = 0;
        write_pos = write_pos + chunk_len;
        cmd_pkt->seg2_len = 0;
    } else {
        cmd_pkt->seg1_ptr = ring_buf + write_pos;
        cmd_pkt->seg1_len = ring_size - write_pos;
        cmd_pkt->seg2_ptr = ring_buf;
        write_pos = chunk_len - cmd_pkt->seg1_len;
        cmd_pkt->seg2_len = write_pos;
        MI_CpuCopy8(src_buf + cmd_pkt->seg1_len, cmd_pkt->seg2_ptr, write_pos);
    }
    MI_CpuCopy8(src_buf, cmd_pkt->seg1_ptr, cmd_pkt->seg1_len);
    prev_write_pos = send_pipe->wrt_write_pos;
    cmd_pkt->next_read_pos = write_pos;
    send_pipe->wrt_write_pos = cmd_pkt->next_read_pos;
    if (sock->flag_mode == SOCL_MODE_UDP) {
        if (!sock->local_port) {
            sock->local_port = CPSi_AllocEphemeralPort();
            sock->cps_local_port = sock->local_port;
        }
        cmd_pkt->local_port = sock->local_port;
        if (!sock->remote_ip || remote_ip) {
            cmd_pkt->remote_ip = remote_ip;
            cmd_pkt->remote_port = remote_port;
        } else {
            cmd_pkt->remote_ip = sock->remote_ip;
            cmd_pkt->remote_port = sock->remote_port;
        }
    } else
        cmd_pkt->remote_ip = 0;
    if (SOCLi_ExecCommandPacketInSendPipe4(send_pipe->owner_socket, cmd_pkt)) {
        chunk_len = 0;
        send_pipe->wrt_write_pos = prev_write_pos;
    }
    return chunk_len;
}
