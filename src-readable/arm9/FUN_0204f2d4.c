// FUN_0204f2d4 - readable. matched: src/arm9/FUN_0204f2d4.c
/* Shut down spawn, save, zone, and aura subsystems, then destroy the Mag manager singleton. */
#include <psz_stage_v3.h>

void MagMgr_Shutdown(void)
{
    StageV3VtableObj *mgr;
    SpawnTimerMgr_DestroyV3();
    SaveBufMgr_DestroyV3();
    ZoneMgr_ReleaseActiveSlotV3();
    ZoneMgr_DestroyV3();
    AuraFxMgr_Shutdown();
    mgr = g_MagMgrV3;
    STAGE_V3_SAFE_DELETE_VT1(mgr, g_MagMgrV3);
}
