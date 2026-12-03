// FUN_020266fc - readable. matched: src/arm9/FUN_020266fc.c
/* Validate socket state and mode, acquire recv-pipe mutex, and read payload via SOCLi_ReadFromCore. */
#include "psz_nns_arm_v4.h"

s32 SOCL_ReadFromEx(SoclSocket4 *sock, void *dst_buf, s32 max_len, u16 *out_port, u32 *out_ip, s32 flags)
{
    SoclRecvPipe4 *recv_pipe;
    s32 block_mode;

    if (SOCL_SocketIsInvalid4(sock))
        return SOCL_ERR_EINVAL;
    if ((flags & SOCL_MSG_DONTWAIT) || !sock->flag_block) {
        if (sock->flag_mode == SOCL_MODE_SSL)
            return SOCL_ERR_EINVAL;
        block_mode = 0;
    } else {
        if (OS_GetProcMode4() == OS_PROCMODE_IRQ)
            return SOCL_ERR_EINVAL;
        block_mode = SOCL_BLOCK_FLAG_WAIT;
    }
    if (!nns4_socl_check_open_plain(sock))
        return SOCL_ERR_ENETRESET_V4;
    if (nns4_socl_is_stream(sock) && (!(NNS4_VOLATILE_S16(sock->state_flags) & SOCL_FLAG_CONNECTED) || (NNS4_VOLATILE_S16(sock->state_flags) & SOCL_FLAG_CLOSING_WRITE)))
        return SOCL_ERR_ENOTCONN;
    recv_pipe = sock->recv_pipe;
    if (!(block_mode & SOCL_BLOCK_FLAG_WAIT)) {
        if (!OS_TryLockMutex4(recv_pipe->mutex))
            return SOCL_ERR_EAGAIN_V4;
    } else
        OS_LockMutex4(recv_pipe->mutex);
    block_mode = SOCLi_ReadFromCore(sock, dst_buf, max_len, out_port, out_ip, block_mode, flags);
    OS_UnlockMutex4(recv_pipe->mutex);
    return block_mode;
}
