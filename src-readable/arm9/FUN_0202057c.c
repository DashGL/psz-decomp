// FUN_0202057c - readable. matched: src/arm9/FUN_0202057c.c
/* Drain and execute every pending VRAM transfer task, decrementing queued byte total. */
#include <psz_nns_arm_v2.h>

void NNS_GfdDoVramTransfer(void)
{
    NnsGfdVramTransferManager *mgr = &g_GfdVramTransferMgr;
    NnsGfdVramTransferTask *task = NNSi_GfdPeekVramTransferTaskQueue(mgr);

    if (!NNSi_GfdPopVramTransferTaskQueue(&mgr->queue))
        return;
    do {
        NNSi_GfdDoVramTransferTask(task);
        mgr->total_bytes -= task->byte_len;
        task = NNSi_GfdPeekVramTransferTaskQueue(mgr);
    } while (NNSi_GfdPopVramTransferTaskQueue(&mgr->queue));
}
