// FUN_020966dc - readable. matched: src/arm9/FUN_020966dc.c
/* Despawn an NPC party slot, notify the AI manager, and compact the remaining roster entries. */
#include <psz_ui_v4.h>

void NpcPartyMgr_RemoveSlot(NpcPartyMgr *mgr, s32 slot_idx)
{
    s32 roster_idx;

    if (NpcPartyGate_IsReady(g_NpcPartyGateCtx) && mgr->active) {
        NpcPartyMgr_ClearSlotEffect(mgr, slot_idx);
        mgr->active_mask &= ~(1u << slot_idx);
        roster_idx = NpcPartyMgr_FindMemberSlot(mgr, slot_idx);
        if (roster_idx < mgr->member_count) {
            FieldActor_DespawnById(mgr->members[roster_idx].actor_id);
            if (mgr->ai_mgr)
                NpcAiMgr_ReleaseSlot(mgr->ai_mgr, &mgr->members[roster_idx], 1);
            mgr->member_count--;
        }
        for (; roster_idx < mgr->member_count; roster_idx++) {
            mgr->members[roster_idx].actor_id = mgr->members[roster_idx + 1].actor_id;
            mgr->members[roster_idx].slot_index = mgr->members[roster_idx + 1].slot_index;
        }
    }
}
