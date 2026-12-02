// FUN_020856bc - readable. matched: src/arm9/FUN_020856bc.c
/* Return the actor pointer for a party slot when it holds an active guest member (role 3). */
#include <psz_gameplay_v3.h>

void *PartyMgr_GetGuestSlotActor(s32 slot_idx)
{
    PartyMgr *mgr = g_PartyMgr;
    if (mgr && slot_idx >= 0 && slot_idx < PARTY_SLOT_COUNT) {
        PartySlotView *view = GP3_PARTY_VIEW_AT(mgr, slot_idx);
        if (view->role_type == PARTY_ROLE_GUEST && view->slot_state != PARTY_SLOT_STATE_EMPTY)
            return view->actor;
    }
    return 0;
}
