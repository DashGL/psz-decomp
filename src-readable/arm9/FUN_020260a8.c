// FUN_020260a8 - readable. matched: src/arm9/FUN_020260a8.c
/* Execute a SOCL command packet on the socket's primary control pipe. */
#include "psz_nns_arm_v3.h"

s32 SOCLi_ExecCommandPacketInCtrlPipe(SoclSocket3 *sock, SoclCmdPacket3 *pkt)
{
    SoclCommandPipe *pipe = SOCLi_GetPrimaryPipe(sock);

    return SOCLi_ExecCommandPacket(pipe, pkt);
}
