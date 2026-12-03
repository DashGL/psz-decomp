// FUN_02026088 - readable. matched: src/arm9/FUN_02026088.c
/* Execute a SOCL command packet on the socket's receive command pipe. */
#include "psz_nns_arm_v3.h"

s32 SOCLi_ExecCommandPacketInRecvPipe(SoclSocket3 *sock, SoclCmdPacket3 *pkt)
{
    return SOCLi_ExecCommandPacket(sock->recv_pipe, pkt);
}
