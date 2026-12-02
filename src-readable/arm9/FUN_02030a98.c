// FUN_02030a98 - readable. matched: src/arm9/FUN_02030a98.c
/* Look up an area flag record in the secondary or primary bank, else reset fallback byte. */
#include <psz_stage_v2.h>

void *AreaFlagMgr_LookupRecord(AreaFlagMgr *mgr, const StageAreaDesc *desc)
{
    if (!desc->bank_kind) {
        if (mgr->secondary)
            return AreaFlagBank_FindRecord(mgr->secondary, desc);
    } else {
        if (mgr->primary)
            return AreaFlagBank_FindRecord(mgr->primary, desc);
    }
    g_AreaFlagSystem.fallback_flag = 0;
    return g_AreaFlagFallback;
}
