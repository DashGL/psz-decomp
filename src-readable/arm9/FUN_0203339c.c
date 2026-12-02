// FUN_0203339c - readable. matched: src/arm9/FUN_0203339c.c
/* Pop and return the top stage command packet when the queue count is in 1..5. */
#include <psz_stage_v2.h>

StageCmdPacket *StageCmdQueue_Pop(StageCmdQueue *queue)
{
    s32 cur_count = queue->count;
    if (cur_count > 0 && cur_count <= STAGE_CMD_QUEUE_CAP) {
        cur_count--;
        queue->count = cur_count;
        return &queue->entries[cur_count];
    }
    return 0;
}
