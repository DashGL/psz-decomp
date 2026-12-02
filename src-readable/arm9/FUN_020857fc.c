// FUN_020857fc - readable. matched: src/arm9/FUN_020857fc.c
/* Check whether the active party slot at slot_idx matches the target area coordinate. */
#include <psz_save.h>

extern PartyMgr *g_PartyMgrAlt;

s32 PartyMgr_MatchSlotAreaCoord(const void *target_coord, s32 slot_idx)
{
    PartyMgr *mgr = g_PartyMgrAlt;

    if (mgr && slot_idx >= 0 && slot_idx < PARTY_SLOT_COUNT) {
        if (mgr->slots[slot_idx].slot_kind == PARTY_SLOT_KIND_LOCAL_REF) {
            s32 local_idx = PartyMgr_GetLocalSlotIndex();

            if (AreaCoord_Matches(&g_PartyMgrAlt->slots[local_idx].area_coord, target_coord) &&
                g_PartyMgrAlt->slots[local_idx].state != PARTY_SLOT_STATE_INACTIVE)
                return 1;
        } else if (mgr->slots[slot_idx].member_id == slot_idx) {
            if (AreaCoord_Matches(&mgr->slots[slot_idx].area_coord, target_coord) &&
                g_PartyMgrAlt->slots[slot_idx].state != PARTY_SLOT_STATE_INACTIVE)
                return 1;
        }
    }
    return 0;
}
