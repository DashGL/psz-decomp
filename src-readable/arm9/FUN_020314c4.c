// FUN_020314c4 - readable. matched: src/arm9/FUN_020314c4.c
/* Drain async filesystem and graphics queues, unload stage resources, and notify the scene object. */
#include <psz_stage_v5.h>

void StageLoader_FlushAndTeardownV5(StageLoaderV5 *loader)
{
    StageZoneMgrV5 *zone_mgr;
    void *ctx;

    for (;;) {
        if (FsAsync_IsIdleV5() == 1) {
            if (!ResMgr_HasPendingV5(ResMgr_GetInstanceV5()))
                break;
        }
        ResMgr_TickPendingV5(ResMgr_GetInstanceV5());
    }
    while (GfxSync_PollV5(), GfxSync_IsBusyV5())
        GfxSync_WaitFrameV5();
    GfxSync_WaitFrameV5();

    ctx = g_StageRenderCtxV5;
    if (ctx)
        GfxCtx_FlushV5(ctx);
    EnemyPool_ClearAllV5();

    if (loader->loaded) {
        StageLoader_UnloadMainV5(loader);
        if (loader->res_sub_b)
            StageLoader_UnloadSubBV5(loader);
        if (loader->res_sub_a)
            StageLoader_UnloadSubAV5(loader);
        loader->loaded = 0;
    }

    ctx = g_StageRenderCtxV5;
    if (ctx)
        GfxCtx_FlushV5(ctx);

    zone_mgr = g_StageZoneMgrV5;
    if (zone_mgr) {
        ctx = zone_mgr->scene_obj;
        if (ctx)
            STAGE_V5_CALL_VT25(ctx);
    }
}
