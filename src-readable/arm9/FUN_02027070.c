// FUN_02027070 - readable. matched: src/arm9/FUN_02027070.c
/* Split a SOCL write request into send-buffer chunks and enqueue them into the send pipe. */
#include "psz_nns_arm_v4.h"

s32 SOCLi_WriteToPipe(SoclSocket4 *sock, const u8 *src_buf, s32 byte_len, u16 remote_port, u32 remote_ip, s32 block_flag)
{
    SoclSocket4 *owner_sock = sock->send_pipe->owner_socket;
    s32 chunk_len;
    s32 sent_bytes = 0;
    s32 min_chunk;
    s32 write_pos;
    s32 snd_buf_size = owner_sock->cps_sndbuf_size;

    if (sock->flag_mode == SOCL_MODE_UDP) {
        if (byte_len > snd_buf_size - SOCL_UDP_HDR_OFFSET)
            return SOCL_ERR_EMSGSIZE;
        min_chunk = byte_len;
    } else {
        min_chunk = snd_buf_size - SOCL_TCP_HDR_OFFSET;
        if (byte_len <= min_chunk)
            min_chunk = byte_len;
    }
    if (byte_len > 0) {
        s32 blocking = block_flag & SOCL_BLOCK_FLAG_WAIT;

        do {
            chunk_len = SOCLi_WaitSendBufferSpace(sock, byte_len, min_chunk, &write_pos, block_flag);
            if (chunk_len > 0) {
                if (SOCLi_WriteBufferToPipe4(sock, src_buf, chunk_len, write_pos, remote_port, remote_ip, block_flag) <= 0)
                    return SOCL_ERR_EAGAIN_V4;
                src_buf += chunk_len;
                byte_len -= chunk_len;
                sent_bytes += chunk_len;
            }
            if (!blocking) {
                if (chunk_len > 0)
                    break;
                return SOCL_ERR_EAGAIN_V4;
            }
        } while (byte_len > 0);
    }
    return sent_bytes;
}
