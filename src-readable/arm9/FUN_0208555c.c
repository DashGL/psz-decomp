// FUN_0208555c - readable. matched: src/arm9/FUN_0208555c.c
/* Return the actor pointer for a party slot when the slot is valid and not in the empty state. */
#include <psz_gameplay_v3.h>

void *PartyMgr_GetSlotActor(s32 slot_idx)
{
    PartyMgr *mgr = g_PartyMgr;
    if (mgr && slot_idx >= 0 && slot_idx < PARTY_SLOT_COUNT) {
        PartySlotView *view = GP3_PARTY_VIEW_AT(mgr, slot_idx);
        if (view->slot_state != PARTY_SLOT_STATE_EMPTY)
            return view->actor;
    }
    return 0;
}
