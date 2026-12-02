// FUN_020c2730 - readable. matched: src/arm9/FUN_020c2730.c
/* Clear the cancel flag and queue an async channel-0 character resource load. */
#include <psz_engine_v5.h>
#pragma opt_propagation off

void G2dResMgr_LoadChan0Async(G2dResMgrOwner *mgr, G2dAsyncResSlots *slots,
                              const void *base_path, u32 user_ctx)
{
    const void *ext_str = ENG5_TO_PTR(g_G2dExtAsync0);

    mgr->canceled = 0;
    ENG5_STRNCPY(g_G2dPathScratch, base_path, G2D_PATH_MAX_LEN);
    ENG5_STRNCAT(g_G2dPathScratch, ext_str, G2D_PATH_MAX_LEN);
    slots->buf_chan0 = AsyncLoader_SubmitFile(g_G2dPathScratch,
                                              ENG5_FN_PTR(G2dResMgr_OnChan0Loaded),
                                              user_ctx, G2D_LOAD_ALIGN);
    slots->task_chan0 = AsyncLoader_GetLastTaskId();
}
