// FUN_020c27b4 - readable. matched: src/arm9/FUN_020c27b4.c
/* Queue an async channel-2 palette resource load and record its loader task ID. */
#include <psz_engine_v5.h>
#pragma opt_propagation off

void G2dResMgr_LoadChan2Async(G2dResMgrOwner *unused_mgr, G2dAsyncResSlots *slots,
                              const void *base_path, u32 user_ctx)
{
    const void *ext_str = ENG5_TO_PTR(g_G2dExtAsync2);

    ENG5_STRNCPY(g_G2dPathScratch, base_path, G2D_PATH_MAX_LEN);
    ENG5_STRNCAT(g_G2dPathScratch, ext_str, G2D_PATH_MAX_LEN);
    slots->buf_chan2 = AsyncLoader_SubmitFile(g_G2dPathScratch,
                                              ENG5_FN_PTR(G2dResMgr_OnChan2Loaded),
                                              user_ctx, G2D_LOAD_ALIGN);
    slots->task_chan2 = AsyncLoader_GetLastTaskId();
}
