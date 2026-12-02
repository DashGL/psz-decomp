// FUN_02085640 - readable. matched: src/arm9/FUN_02085640.c
/* Find and return the active PartyActor whose member_id matches local_member_id. */
#include <psz_save.h>

extern PartyMgr *g_PartyMgr;

PartyActor *PartyMgr_GetLocalActor(void)
{
    s32 slot_idx;
    PartyMgr *mgr = g_PartyMgr;

    if (mgr) {
        for (slot_idx = 0; slot_idx < PARTY_SLOT_COUNT; slot_idx++)
            if (mgr->local_member_id == mgr->slots[slot_idx].member_id &&
                mgr->slots[slot_idx].state != PARTY_SLOT_STATE_INACTIVE)
                return mgr->slots[slot_idx].actor;
    }
    return 0;
}
