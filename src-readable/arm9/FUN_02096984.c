// FUN_02096984 - readable. matched: src/arm9/FUN_02096984.c
/* Remove all five NPC party slots, clear pending/active masks, and reset the party state block. */
#include <psz_ui_v4.h>

void NpcPartyMgr_ClearAll(NpcPartyMgr *mgr)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < NPC_PARTY_SLOT_COUNT; slot_idx++)
        NpcPartyMgr_RemoveSlot(mgr, slot_idx);
    mgr->pending_mask = 0;
    mgr->active_mask = 0;
    NpcPartyState_Reset(mgr->party_state);
}
