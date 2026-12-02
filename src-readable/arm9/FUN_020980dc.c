// FUN_020980dc - readable. matched: src/arm9/FUN_020980dc.c
/* Query the world target position associated with an active NPC party behavior slot. */
#include <psz_ui_v5.h>

s32 NpcPartyAi_QuerySlotTarget(NpcPartyAiMgr *mgr, s32 slot_idx, void *out_pos)
{
    if (slot_idx >= 0 && slot_idx < NPC_PARTY_SLOT_COUNT && mgr->behavior_slots[slot_idx]) {
        if (NpcPartyAi_ResolveTargetPos(mgr, slot_idx, UI_TO_U32(mgr->target_refs[slot_idx].target_id), out_pos))
            return 1;
    }
    return 0;
}
