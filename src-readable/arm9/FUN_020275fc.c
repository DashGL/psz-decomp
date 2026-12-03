// FUN_020275fc - readable. matched: src/arm9/FUN_020275fc.c
/* Initiate write-side shutdown on a connected SOCL socket via its send command pipe. */
#include "psz_nns_arm_v4.h"

s32 SOCL_Shutdown(SoclSocket4 *sock)
{
    SoclSendPipe4 *send_pipe;

    if (SOCL_SocketIsInvalid4(sock))
        return SOCL_ERR_EINVAL;
    if (!nns4_socl_check_open(sock))
        return SOCL_ERR_ENETRESET_V4;
    if (!(NNS4_VOLATILE_S16(sock->state_flags) & SOCL_FLAG_CONNECTED) || (NNS4_VOLATILE_S16(sock->state_flags) & SOCL_FLAG_CLOSING_WRITE))
        return SOCL_ERR_ENOTCONN;
    NNS4_VOLATILE_S16(sock->state_flags) |= SOCL_FLAG_CLOSING_WRITE;
    send_pipe = sock->send_pipe;
    if (send_pipe && send_pipe->owner_socket) {
        void *cmd_pkt = SOCLi_CreateCommandPacket4(NNS4_FN_PTR(SOCLi_ShutdownCallBack4), send_pipe->owner_socket, sock->flag_block);

        if (!cmd_pkt)
            return SOCL_ERR_ENOBUFS_V4;
        return SOCLi_ExecCommandPacketInSendPipe4(send_pipe->owner_socket, cmd_pkt);
    }
    return 0;
}
