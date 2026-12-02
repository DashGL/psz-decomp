// FUN_02033270 - readable. matched: src/arm9/FUN_02033270.c
/* Destroy and clear the global stage command queue pointer if allocated. */
#include <psz_stage_v2.h>

void StageCmdQueue_Destroy(void)
{
    StageCmdQueue *queue = g_StageCmdQueue;
    STAGE_V2_SAFE_DELETE_RAW(queue, g_StageCmdQueue);
}
