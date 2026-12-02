// FUN_0209ec60 - readable. matched: src/arm9/FUN_0209ec60.c
/* Allocate and publish the global world-FX slot manager singleton if not already active. */
#include <psz_ui_v3.h>

s32 WorldFxSlotMgr_CreateSingleton(WorldFxSlotMgr **out_mgr)
{
    if (!g_ActiveWorldFxSlotMgr) {
        WorldFxSlotMgr *mgr = psz_new(WORLD_FX_SLOT_MGR_BYTES);

        if (mgr)
            mgr = WorldFxSlotMgr_Ctor(mgr);
        *out_mgr = mgr;
        g_ActiveWorldFxSlotMgr = mgr;
        return 1;
    }
    return 0;
}
