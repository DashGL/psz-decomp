// FUN_02097fd0 - readable. matched: src/arm9/FUN_02097fd0.c
/* Apply a new formation or tactic mode across all active NPC party slots and wake live actors. */
#include <psz_ui_v5.h>

void NpcPartyAi_SetTacticMode(NpcPartyAiMgr *mgr, s32 tactic_mode)
{
    s32 slot_idx;

    if (mgr->formation_mode == tactic_mode || mgr->tactic_mode == tactic_mode)
        return;
    if (tactic_mode >= 0 && tactic_mode < NPC_PARTY_SLOT_COUNT)
        mgr->formation_mode = tactic_mode;
    else
        mgr->tactic_mode = tactic_mode;
    for (slot_idx = 0; slot_idx < NPC_PARTY_SLOT_COUNT; slot_idx++) {
        if (mgr->behavior_slots[slot_idx] && mgr->actor_slots[slot_idx]) {
            void *field_actor;

            NpcBehaviorSlot_SetTactic(mgr->behavior_slots[slot_idx], tactic_mode, 0);
            field_actor = NpcActorSlot_GetFieldActor(mgr->actor_slots[slot_idx]);
            if (field_actor && !FieldActor_IsDownOrLocked(field_actor))
                NpcPartyAi_IssueActionCmd(mgr, slot_idx, NPC_PARTY_CMD_REFRESH_TACTIC, 0);
        }
    }
}
