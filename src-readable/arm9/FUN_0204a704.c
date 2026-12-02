// FUN_0204a704 - readable. matched: src/arm9/FUN_0204a704.c
/* Construct the AuraFxMgr singleton, clear headers/slot tables, and register g_AuraFxMgr. */
#include <psz_combat.h>

AuraFxMgr *AuraFxMgr_Ctor(AuraFxMgr *mgr)
{
    s32 slot_idx;

    mgr->vtable = g_AuraFxMgrVtbl;
    mgr->head = 0;
    mgr->view_a0 = 0;
    mgr->view_a1 = 0;
    mgr->view_b0 = 0;
    mgr->view_b1 = 0;
    mgr->active_flag = 1;
    mgr->_unk64 = 0;
    for (slot_idx = 0; slot_idx < AURAFX_MGR_TABLE_SLOTS; slot_idx++) {
        mgr->slot_a[slot_idx] = COMBAT_INVALID_INDEX;
        mgr->slot_b[slot_idx] = COMBAT_INVALID_INDEX;
    }
    g_AuraFxMgr = mgr;
    return mgr;
}
