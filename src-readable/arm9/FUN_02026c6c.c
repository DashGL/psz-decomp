// FUN_02026c6c - readable. matched: src/arm9/FUN_02026c6c.c
/* Queue a non-blocking receive-buffer consume command once buffered consumption reaches threshold. */
#include <psz_nns_arm_v2.h>

s32 SOCLi_ConsumeBuffer(SoclSocket *sock)
{
    SoclRecvPipe *pipe = sock->recv_pipe;
    SoclCmdPacket *cmd;

    if (pipe->consumed < pipe->consumed_min)
        return 0;
    cmd = SOCLi_CreateCommandPacket(&k_SoclConsumeCallHandler, sock, SOCL_FLAGBLOCK_NOBLOCK);
    if (!cmd)
        return SOC_ENOBUFS;
    return SOCLi_ExecCommandPacketInRecvPipe(sock, cmd);
}
