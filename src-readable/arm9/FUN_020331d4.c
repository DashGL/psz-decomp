// FUN_020331d4 - readable. matched: src/arm9/FUN_020331d4.c
/* Initialize a 1-argument stage command packet and attach the active runtime context. */
#include <psz_stage_v2.h>

StageCmdPacket *StageCmd_Init1Arg(StageCmdPacket *pkt, u32 cmd_type)
{
    StageCmd_InitHeader(pkt);
    pkt->cmd_type = cmd_type;
    pkt->param_a = 0;
    pkt->param_b = 0;
    StageCmd_AttachCtx(pkt, &g_StageRuntimeCtx->cmd_ctx);
    return pkt;
}
