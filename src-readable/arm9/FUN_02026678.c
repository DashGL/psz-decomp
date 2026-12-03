// FUN_02026678 - readable. matched: src/arm9/FUN_02026678.c
/* Execute a SOCL bind/connect command on the recv pipe and update socket state flags. */
#include "psz_nns_arm_v4.h"

s32 SOCLi_BindCallBack(SoclCmdPacket4 *pkt)
{
    SoclSocket4 *sock = pkt->socket;
    SoclRecvPipe4 *recv_pipe = sock->recv_pipe;
    s32 conn_err = 0;

    OS_LockMutex4(recv_pipe->mutex);
    CPS_SocBind4(pkt->local_port, pkt->remote_port, pkt->remote_ip);
    recv_pipe->consumed = conn_err;
    if (pkt->flag_mode == SOCL_MODE_TCP || pkt->flag_mode == SOCL_MODE_SSL)
        conn_err = CPS_SocConnect4();
    OS_UnlockMutex4(recv_pipe->mutex);
    if (conn_err) {
        NNS4_VOLATILE_S16(sock->state_flags) |= SOCL_FLAG_ERROR;
        return SOCL_ERR_ECONNREFUSED;
    } else {
        NNS4_VOLATILE_S16(sock->state_flags) |= SOCL_FLAG_CONNECTED;
        return 0;
    }
}
