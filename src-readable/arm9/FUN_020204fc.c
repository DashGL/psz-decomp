// FUN_020204fc - readable. matched: src/arm9/FUN_020204fc.c
/* Return the address of the front task entry in a VRAM transfer task ring queue. */
#include "psz_nns_arm_v4.h"

u32 NNSi_GfdPeekVramTransferTaskQueue(const NnsGfdVramTransferQueue4 *queue)
{
    return queue->task_array_addr + NNS4_U32(queue->front_idx) * 16;
}
