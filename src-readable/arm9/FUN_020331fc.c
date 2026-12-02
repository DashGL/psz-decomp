// FUN_020331fc - readable. matched: src/arm9/FUN_020331fc.c
/* Initialize a 2-argument stage command packet and attach the active runtime context. */
#include <psz_stage_v2.h>

StageCmdPacket *StageCmd_Init2Args(StageCmdPacket *pkt, u32 cmd_type, u32 param_a)
{
    StageCmd_InitHeader(pkt);
    pkt->cmd_type = cmd_type;
    pkt->param_a = param_a;
    pkt->param_b = 0;
    StageCmd_AttachCtx(pkt, &g_StageRuntimeCtx->cmd_ctx);
    return pkt;
}
