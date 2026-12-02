// FUN_02033338 - readable. matched: src/arm9/FUN_02033338.c
/* Push a stage command onto the queue, clearing on reset commands and rejecting duplicates. */
#include <psz_stage_v2.h>

s32 StageCmdQueue_Push(StageCmdQueue *queue, const StageCmdPacket *pkt)
{
    if (pkt->cmd_type == STAGE_CMD_TYPE_RESET)
        queue->count = 0;
    if (StageCmdQueue_Contains(queue, pkt->cmd_type))
        return 0;
    if (queue->count < STAGE_CMD_QUEUE_CAP) {
        StageCmd_CopyEntry(&queue->entries[queue->count], pkt);
        queue->count++;
        return 1;
    }
    return 0;
}
