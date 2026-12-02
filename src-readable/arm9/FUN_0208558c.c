// FUN_0208558c - readable. matched: src/arm9/FUN_0208558c.c
/* Return the PartyActor for slot_idx when the slot is valid and not inactive. */
#include <psz_save.h>

extern PartyMgr *g_PartyMgr;

PartyActor *PartyMgr_GetSlotActor(s32 slot_idx)
{
    PartyMgr *mgr = g_PartyMgr;

    if (mgr && slot_idx >= 0 && slot_idx < PARTY_SLOT_COUNT) {
        s32 slot_off = PARTY_SLOT_OFFSET(slot_idx);

        if (PARTY_SLOT_STATE_AT(mgr, slot_off) != PARTY_SLOT_STATE_INACTIVE)
            return PARTY_SLOT_ACTOR_AT(mgr, slot_off);
    }
    return 0;
}
