// FUN_02085684 - readable. matched: src/arm9/FUN_02085684.c
/* Return the actor pointer for a party slot when it holds an active NPC member (role 2). */
#include <psz_gameplay_v3.h>

void *PartyMgr_GetNpcSlotActor(s32 slot_idx)
{
    PartyMgr *mgr = g_PartyMgr;
    if (mgr && slot_idx >= 0 && slot_idx < PARTY_SLOT_COUNT) {
        PartySlotView *view = GP3_PARTY_VIEW_AT(mgr, slot_idx);
        if (view->role_type == PARTY_ROLE_NPC && view->slot_state != PARTY_SLOT_STATE_EMPTY)
            return view->actor;
    }
    return 0;
}
