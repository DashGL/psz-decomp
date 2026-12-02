// FUN_02030a80 - readable. matched: src/arm9/FUN_02030a80.c
/* Reset the primary area flag bank and bind it to the descriptor's area ID. */
#include <psz_stage_v2.h>

void AreaFlagMgr_SelectPrimaryArea(AreaFlagMgr *mgr, const StageAreaDesc *desc)
{
    AreaFlagBank *bank = mgr->primary;
    if (bank) {
        AreaFlagBank_Clear(bank);
        bank->active_area = desc->area_id;
    }
}
