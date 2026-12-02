// FUN_0203324c - readable. matched: src/arm9/FUN_0203324c.c
/* Lazily allocate and construct the global 84-byte stage command queue. */
#include <psz_stage_v2.h>

void StageCmdQueue_Create(void)
{
    if (!g_StageCmdQueue) {
        StageCmdQueue *queue = psz_new(STAGE_CMD_QUEUE_SIZE);
        if (queue)
            queue = StageCmdQueue_Ctor(queue);
        g_StageCmdQueue = queue;
    }
}
