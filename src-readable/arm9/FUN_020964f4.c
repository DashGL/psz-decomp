// FUN_020964f4 - readable. matched: src/arm9/FUN_020964f4.c
/* Snapshot active NPC party state, release all active ally members, and reset the party manager. */
#include <psz_ui_v7.h>

#pragma opt_propagation off

void NpcPartyMgr_ClearActiveSlots(NpcPartyMgr *mgr)
{
    s16 summary[4];
    s32 idx;

    if (mgr->live_obj) {
        mgr->saved_a = mgr->live_obj->saved_a;
        mgr->saved_b = mgr->live_obj->saved_b;
    }
    for (idx = 0; idx < mgr->count; idx++) {
        if (UiV7_TestBitU16(&mgr->active_mask, mgr->slots[idx].slot_index)) {
            NpcPartyMgr *slot_view = UIV7_STRIDE_PTR(NpcPartyMgr, mgr, idx, 8);
            mgr->saved_mask |= (1 << UIV7_VOLATILE_S32(slot_view->slots[0].slot_index));
            NpcStats_ReadSummary(summary, slot_view->slots[0].npc_id);
            mgr->saved_vals[idx] = summary[3];
        }
        NpcParty_ReleaseMember(mgr->slots[idx].npc_id);
    }
    NpcParty_ReleaseLiveObj(&mgr->live_obj);
    NpcAiMgr_ClearAll();
    mgr->count = 0;
    mgr->active_flag = 0;
}
