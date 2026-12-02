// FUN_020855bc - readable. matched: src/arm9/FUN_020855bc.c
/* Query a party slot's active status when the slot is occupied and matches its member index. */
#include <psz_gameplay_v4.h>

s32 PartyMgr_GetMemberStatus(s32 slot_idx)
{
    PartyMgr *mgr = g_PartyMgr;

    if (mgr && slot_idx >= 0 && slot_idx < PARTY_SLOT_COUNT) {
        PartySlotView *slot = GP4_PARTY_SLOT_VIEW(mgr, slot_idx);
        if (slot_idx == slot->member_idx && slot->slot_state != PARTY_SLOT_STATE_EMPTY)
            return Gp4_PartyGetSlotStatus(slot_idx, mgr->local_slot_idx);
    }
    return 0;
}
