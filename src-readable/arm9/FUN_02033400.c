// FUN_02033400 - readable. matched: src/arm9/FUN_02033400.c
/* Construct a 1-argument stage command packet and push it onto the command queue. */
#include <psz_stage_v2.h>

s32 StageCmdQueue_Push1Arg(StageCmdQueue *queue, u32 cmd_type)
{
    StageCmdPacket pkt;
    StageCmd_Init1Arg(&pkt, cmd_type);
    return StageCmdQueue_Push(queue, &pkt);
}
