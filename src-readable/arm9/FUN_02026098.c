// FUN_02026098 - readable. matched: src/arm9/FUN_02026098.c
/* Execute a SOCL command packet on the socket's send command pipe. */
#include "psz_nns_arm_v3.h"

s32 SOCLi_ExecCommandPacketInSendPipe(SoclSocket3 *sock, SoclCmdPacket3 *pkt)
{
    return SOCLi_ExecCommandPacket(sock->send_pipe, pkt);
}
