// FUN_020201c4 - readable. matched: src/arm9/FUN_020201c4.c
/* Return non-zero if the VRAM transfer task queue contains no tasks. */
#include <psz_nns_arm_v2.h>

s32 NNSi_GfdIsVramTransferTaskQueueEmpty(NnsGfdVramTransferTaskQueue *queue)
{
    return queue->count == 0;
}
