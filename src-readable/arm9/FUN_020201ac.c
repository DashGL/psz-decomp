// FUN_020201ac - readable. matched: src/arm9/FUN_020201ac.c
/* Return non-zero if the VRAM transfer task queue has reached capacity. */
#include <psz_nns_arm_v2.h>

s32 NNSi_GfdIsVramTransferTaskQueueFull(NnsGfdVramTransferTaskQueue *queue)
{
    return queue->count == queue->capacity;
}
