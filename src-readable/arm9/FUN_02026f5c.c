// FUN_02026f5c - readable. matched: src/arm9/FUN_02026f5c.c
/* Validate socket state, lock the send-pipe mutex, and write payload bytes via SOCLi_WriteToPipe. */
#pragma opt_propagation off
#include "psz_nns_arm_v4.h"

s32 SOCL_WriteTo(SoclSocket4 *sock, const void *src_buf, s32 byte_len, u16 remote_port, u32 remote_ip, s32 flags)
{
    SoclSendPipe4 *send_pipe;
    s32 block_mode;
    s32 written;

    if (SOCL_SocketIsInvalid4(sock))
        return SOCL_ERR_EINVAL;
    if (!nns4_socl_check_open_plain(sock))
        return SOCL_ERR_ENETRESET_V4;
    if (nns4_socl_is_stream(sock)) {
        if (!(NNS4_VOLATILE_S16(sock->state_flags) & SOCL_FLAG_CONNECTED) || (NNS4_VOLATILE_S16(sock->state_flags) & SOCL_FLAG_CLOSING_WRITE))
            return SOCL_ERR_ENOTCONN;
    }
    send_pipe = sock->send_pipe;
    if ((flags & SOCL_MSG_DONTWAIT) || !sock->flag_block) {
        if (!OS_TryLockMutex4(send_pipe->mutex))
            return SOCL_ERR_EAGAIN_V4;
        block_mode = 0;
    } else {
        OS_LockMutex4(send_pipe->mutex);
        block_mode = SOCL_BLOCK_FLAG_WAIT;
    }
    written = SOCLi_WriteToPipe(sock, src_buf, byte_len, remote_port, remote_ip, block_mode);
    OS_UnlockMutex4(send_pipe->mutex);
    return written;
}
