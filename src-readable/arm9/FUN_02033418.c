// FUN_02033418 - readable. matched: src/arm9/FUN_02033418.c
/* Construct a 2-argument stage command packet and push it onto the command queue. */
#include <psz_stage_v2.h>

s32 StageCmdQueue_Push2Args(StageCmdQueue *queue, u32 cmd_type, u32 param_a)
{
    StageCmdPacket pkt;
    StageCmd_Init2Args(&pkt, cmd_type, param_a);
    return StageCmdQueue_Push(queue, &pkt);
}
