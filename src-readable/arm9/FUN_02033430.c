// FUN_02033430 - readable. matched: src/arm9/FUN_02033430.c
/* Construct a 3-argument stage command packet and push it onto the command queue. */
#include <psz_stage_v2.h>

s32 StageCmdQueue_Push3Args(StageCmdQueue *queue, u32 cmd_type, u32 param_a, u32 param_b)
{
    StageCmdPacket pkt;
    StageCmd_Init3Args(&pkt, cmd_type, param_a, param_b);
    return StageCmdQueue_Push(queue, &pkt);
}
