// FUN_02030994 - readable. matched: src/arm9/FUN_02030994.c
/* Lazily allocate and construct the global area flag manager and reset the fallback byte. */
#include <psz_stage_v2.h>

void AreaFlagSystem_Create(void)
{
    if (!g_AreaFlagSystem.manager) {
        AreaFlagMgr *mgr = psz_new(AREA_FLAG_MGR_SIZE);
        if (mgr)
            mgr = AreaFlagMgr_Ctor(mgr);
        g_AreaFlagSystem.manager = mgr;
    }
    g_AreaFlagSystem.fallback_flag = 0;
}
