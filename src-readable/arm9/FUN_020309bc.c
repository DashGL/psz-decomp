// FUN_020309bc - readable. matched: src/arm9/FUN_020309bc.c
/* Tear down and free the global area flag manager if present. */
#include <psz_stage_v2.h>

void AreaFlagSystem_Destroy(void)
{
    AreaFlagMgr *mgr = g_AreaFlagSystem.manager;
    STAGE_V2_SAFE_DELETE(mgr, AreaFlagMgr_Dtor, g_AreaFlagSystem.manager);
}
