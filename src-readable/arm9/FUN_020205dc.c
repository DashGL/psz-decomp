// FUN_020205dc - readable. matched: src/arm9/FUN_020205dc.c
/* Append a new VRAM transfer task to the global queue and accumulate its queued size. */
#include "psz_nns_arm_v4.h"

u32 NNS_GfdRegisterNewVramTransferTask(u32 type, u32 src_addr, u32 dst_addr, u32 byte_size)
{
    NnsGfdVramTransferQueue4 *queue = &g_NnsGfdVramTransferQueue;
    NnsGfdVramTransferTask4 *task;

    if (NNSi_GfdIsVramTransferTaskQueueFull4(queue))
        return 0;
    task = NNS4_PTR(NNSi_GfdGetBackVramTransferTaskQueue(queue));
    task->type = type;
    task->dst_addr = dst_addr;
    task->src_addr = src_addr;
    task->byte_size = byte_size;
    NNSi_GfdPushVramTransferTaskQueue4(queue);
    queue->total_bytes += task->byte_size;
    return 1;
}
