// FUN_020204c0 - readable. matched: src/arm9/FUN_020204c0.c
/* Advance the VRAM transfer task queue rear slot and increment task count if space remains. */
#include <psz_nns_arm_v2.h>

s32 NNSi_GfdPushVramTransferTaskQueue(NnsGfdVramTransferTaskQueue *queue)
{
    if (NNSi_GfdIsVramTransferTaskQueueFull(queue))
        return 0;
    queue->rear_idx = NNSi_GfdGetNextVramTransferTaskIdx(queue, queue->rear_idx);
    queue->count = NNS2_U16(queue->count + 1);
    return 1;
}
