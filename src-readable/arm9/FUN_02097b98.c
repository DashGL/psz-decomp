// FUN_02097b98 - readable. matched: src/arm9/FUN_02097b98.c
/* Initialize the NPC party AI manager's five member slots, default tactics, and helper sub-objects. */
#include <psz_ui_v5.h>

NpcPartyAiMgr *NpcPartyAi_Ctor(NpcPartyAiMgr *mgr)
{
    s32 slot_idx;

    Ui_MemZero(mgr->actor_slots, NPC_PARTY_SLOT_ARRAY_BYTES);
    Ui_MemZero(mgr->behavior_slots, NPC_PARTY_SLOT_ARRAY_BYTES);
    Ui_MemZero(mgr->cooldown_tables, NPC_PARTY_SLOT_ARRAY_BYTES);
    mgr->formation_mode = 0;
    mgr->tactic_mode = NPC_PARTY_TACTIC_DEFAULT;
    mgr->sync_counter = 0;
    mgr->timer_a = 0;
    mgr->timer_b = 0;
    mgr->default_cooldown = NPC_PARTY_COOLDOWN_DEFAULT;
    mgr->flags = 0;
    NpcAuxSub_Init(mgr->aux_sub);
    mgr->shared_handle = 0;
    for (slot_idx = 0; slot_idx < NPC_PARTY_SLOT_COUNT; slot_idx++) {
        mgr->actor_slots[slot_idx] = 0;
        mgr->behavior_slots[slot_idx] = 0;
        mgr->target_refs[slot_idx].target_id = NPC_PARTY_TARGET_NONE;
        mgr->target_refs[slot_idx].state_val = 0;
        mgr->cooldown_tables[slot_idx] = 0;
    }
    NpcNavSub_Init(mgr->nav_sub);
    NpcSharedHandle_Init(&mgr->shared_handle);
    return mgr;
}
