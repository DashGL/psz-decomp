// FUN_0202050c - readable. matched: src/arm9/FUN_0202050c.c
/* Return the address of the rear task entry in a VRAM transfer task ring queue. */
#include "psz_nns_arm_v4.h"

u32 NNSi_GfdGetBackVramTransferTaskQueue(const NnsGfdVramTransferQueue4 *queue)
{
    return queue->task_array_addr + NNS4_U32(queue->rear_idx) * 16;
}
