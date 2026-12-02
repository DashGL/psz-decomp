// FUN_020855fc - readable. matched: src/arm9/FUN_020855fc.c
/* Check whether the active party member in slot_idx shares a group with the local player. */
#include <psz_save.h>

extern PartyMgr *g_PartyMgr;

s32 PartyMgr_IsSlotInLocalGroup(s32 slot_idx)
{
    PartyMgr *mgr = g_PartyMgr;

    if (mgr && slot_idx >= 0 && slot_idx < PARTY_SLOT_COUNT) {
        s32 member_id = mgr->slots[slot_idx].member_id;

        if (member_id != PARTY_MEMBER_NONE && mgr->slots[slot_idx].state != PARTY_SLOT_STATE_INACTIVE)
            return PartyMgr_IsSameGroup(member_id, mgr->local_member_id);
    }
    return 0;
}
