// FUN_02026ad0 - readable. matched: src/arm9/FUN_02026ad0.c
/* Allocate and dispatch a blocking receive command packet on the socket's receive pipe. */
#include <psz_nns_arm_v2.h>

s32 SOCLi_ReadCall(SoclSocket *sock, s32 buf, s32 len, s32 out_port, s32 out_ip)
{
    SoclCmdPacket *cmd = SOCLi_CreateCommandPacket(&k_SoclReadCallHandler, sock, SOCL_FLAGBLOCK_BLOCK);

    cmd->buffer = buf;
    cmd->buffer_len = len;
    cmd->remote_port = out_port;
    cmd->remote_ip = out_ip;
    return SOCLi_ExecCommandPacketInRecvPipe(sock, cmd);
}
