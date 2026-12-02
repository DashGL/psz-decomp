// FUN_0204f298 - readable. matched: src/arm9/FUN_0204f298.c
/* Create the Mag manager singleton and start up aura, zone, save, and spawn subsystems. */
#include <psz_stage_v3.h>

void MagMgr_Startup(void)
{
    if (!g_MagMgrV3) {
        StageV3VtableObj *mgr = psz_new(MAG_MGR_SIZE);
        if (mgr)
            STAGE_V3_ASSIGN_VTABLE(mgr->vtable, g_MagMgrVtableV3);
        g_MagMgrV3 = mgr;
    }
    AuraFxMgr_Startup();
    ZoneMgr_CreateV3();
    ZoneMgr_ClearActiveSlotV3();
    SaveBufMgr_InitV3();
    SpawnTimerMgr_CreateV3();
}
