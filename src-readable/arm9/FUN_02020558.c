// FUN_02020558 - readable. matched: src/arm9/FUN_02020558.c
/* Initialize the global VRAM transfer manager with a caller-supplied task ring buffer. */
#include <psz_nns_arm_v2.h>

void NNS_GfdInitVramTransferManager(NnsGfdVramTransferTask *tasks, u32 capacity)
{
    g_GfdVramTransferMgr.queue.tasks = tasks;
    g_GfdVramTransferMgr.queue.capacity = capacity;
    NNSi_GfdResetVramTransferTaskQueue(g_GfdVramTransferMgrInit);
}
