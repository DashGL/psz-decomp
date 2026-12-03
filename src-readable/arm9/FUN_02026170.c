// FUN_02026170 - readable. matched: src/arm9/FUN_02026170.c
/* Allocate a SOCL socket from sock_spec and run its blocking initialization command. */
#include "psz_nns_arm_v3.h"

s32 SOCL_CreateSocket(const SoclSocketParam *sock_spec)
{
    SoclSocket3 *sock = SOCLi_AllocSocket(sock_spec);

    if (!sock)
        return SOCL_ERR_ENOMEM;
    SOCLi_ExecCommandPacketInCtrlPipe(sock, SOCLi_CreateCommandPacket(NNS3_FN_PTR(SOCLi_CreateSocketCallBack), sock, NNS3_MSG_BLOCK));
    return NNS3_S32(sock);
}
