// FUN_02020478 - readable. matched: src/arm9/FUN_02020478.c
/* Flush source memory from data cache and dispatch a single VRAM transfer task. */
#include <psz_nns_arm_v2.h>

void NNSi_GfdDoVramTransferTask(NnsGfdVramTransferTask *task)
{
    NnsGfdVramTransferFn transfer_fn = k_GfdVramTransferTable[task->transfer_type];

    DC_FlushRange(task->src_addr, task->byte_len);
    transfer_fn(task->src_addr, task->dst_addr, task->byte_len);
}
