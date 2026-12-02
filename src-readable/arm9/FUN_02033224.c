// FUN_02033224 - readable. matched: src/arm9/FUN_02033224.c
/* Initialize a 3-argument stage command packet and attach the active runtime context. */
#include <psz_stage_v2.h>

StageCmdPacket *StageCmd_Init3Args(StageCmdPacket *pkt, u32 cmd_type, u32 param_a, u32 param_b)
{
    StageCmd_InitHeader(pkt);
    pkt->cmd_type = cmd_type;
    pkt->param_a = param_a;
    pkt->param_b = param_b;
    StageCmd_AttachCtx(pkt, &g_StageRuntimeCtx->cmd_ctx);
    return pkt;
}
