// FUN_02098214 - readable. matched: src/arm9/FUN_02098214.c
/* Reset one NPC party member's action cooldown entry to the manager's default cooldown ticks. */
#include <psz_ui_v5.h>

void NpcPartyAi_ResetActionCooldown(NpcPartyAiMgr *mgr, s32 member_idx, s32 action_idx)
{
    if (member_idx >= 0 && member_idx < NPC_PARTY_SLOT_COUNT) {
        s32 action_count = NpcDataTable_GetActionCount(NpcDataTable_Get(), member_idx);
        if (action_idx >= 0 && action_idx < action_count)
            mgr->cooldown_tables[member_idx][action_idx] = mgr->default_cooldown;
    }
}
