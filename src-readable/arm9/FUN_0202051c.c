// FUN_0202051c - readable. matched: src/arm9/FUN_0202051c.c
/* Advance the VRAM transfer task queue front slot and decrement task count if non-empty. */
#include <psz_nns_arm_v2.h>

s32 NNSi_GfdPopVramTransferTaskQueue(NnsGfdVramTransferTaskQueue *queue)
{
    if (NNSi_GfdIsVramTransferTaskQueueEmpty(queue))
        return 0;
    queue->front_idx = NNSi_GfdGetNextVramTransferTaskIdx(queue, queue->front_idx);
    queue->count = NNS2_U16(queue->count - 1);
    return 1;
}
