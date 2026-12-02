// FUN_02030dd0 - readable. matched: src/arm9/FUN_02030dd0.c
/* Build an area descriptor from source and look up its record in the global flag manager. */
#include <psz_stage_v2.h>

void *AreaFlagSystem_FindByKey(void *source)
{
    StageAreaDesc desc;
    AreaFlagMgr *mgr = g_AreaFlagMgrPtr;
    AreaFlagKey_Build(&desc, source);
    return AreaFlagMgr_LookupRecord(mgr, &desc);
}
