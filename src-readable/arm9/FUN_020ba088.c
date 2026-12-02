// FUN_020ba088 - readable. matched: src/arm9/FUN_020ba088.c
/* Initialize NitroSDK FS on DMA channel 3 and allocate the async file manager singleton. */
#include <psz_engine_v4.h>

AsyncTaskNode *AsyncFileMgr_Create(void)
{
    AsyncTaskNode *mgr;

    FS_Init(ASYNC_FS_DMA_CHANNEL);
    mgr = HeapSys_AllocSmall(ASYNC_MGR_ALLOC_SIZE);
    if (mgr)
        mgr = AsyncFileMgr_Ctor(mgr, 0);
    return mgr;
}
