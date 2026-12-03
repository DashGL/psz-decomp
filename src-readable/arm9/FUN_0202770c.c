// FUN_0202770c - readable. matched: src/arm9/FUN_0202770c.c
/* Mark a SOCL socket as closing and enqueue asynchronous close teardown on its control pipe. */
#include "psz_nns_arm_v4.h"

s32 SOCL_Close(SoclSocket4 *sock)
{
    SoclCmdPacket4 *close_pkt;

    if (NNS4_S32(sock) <= 0)
        return SOCL_ERR_EINVAL;
    if (SOCL_SocketIsInTrash4(sock))
        return SOCL_ERR_EINPROGRESS_V4;
    if (SOCL_SocketIsInvalid4(sock))
        return 0;
    if (!nns4_socl_check_open(sock))
        return SOCL_ERR_ENETRESET_V4;
    if (NNS4_VOLATILE_S16(sock->state_flags) & SOCL_FLAG_CLOSING)
        return SOCL_ERR_EINPROGRESS_V4;
    NNS4_VOLATILE_S16(sock->state_flags) |= SOCL_FLAG_CLOSE_MASK;
    if (nns4_socl_is_stream(sock))
        SOCLi_SendCommandPacket4(sock->send_pipe, 0);
    close_pkt = SOCLi_CreateCommandPacket4(NNS4_FN_PTR(SOCLi_CloseSocketCallBack), sock, SOCL_BLOCK_FLAG_WAIT);
    close_pkt->reply_queue = 0;
    SOCLi_SendCommandPacketToCtrlPipe4(sock, close_pkt);
    return 0;
}
