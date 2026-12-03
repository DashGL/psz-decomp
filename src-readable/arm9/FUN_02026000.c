// FUN_02026000 - readable. matched: src/arm9/FUN_02026000.c
/* Send a command packet to the socket's primary control pipe. */
#include "psz_nns_arm_v3.h"

s32 SOCLi_SendCommandPacketToCtrlPipe(SoclSocket3 *sock, SoclCmdPacket3 *pkt)
{
    SoclCommandPipe *pipe = SOCLi_GetPrimaryPipe(sock);

    return SOCLi_SendCommandPacket(pipe, pkt);
}
