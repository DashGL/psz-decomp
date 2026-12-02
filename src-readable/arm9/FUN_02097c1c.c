// FUN_02097c1c - readable. matched: src/arm9/FUN_02097c1c.c
/* Tear down all five NPC party AI member slots, free their cooldown tables, and release the shared handle. */
#include <psz_ui_v5.h>

NpcPartyAiMgr *NpcPartyAi_Dtor(NpcPartyAiMgr *mgr)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < NPC_PARTY_SLOT_COUNT; slot_idx++) {
        NpcActorSlot *actor_slot = mgr->actor_slots[slot_idx];
        void *behavior_slot;

        if (actor_slot) {
            NpcActorSlot_DeletePtr(actor_slot);
            mgr->actor_slots[slot_idx] = 0;
        }
        behavior_slot = mgr->behavior_slots[slot_idx];
        if (behavior_slot) {
            NpcBehaviorSlot_DeletePtr(behavior_slot);
            mgr->behavior_slots[slot_idx] = 0;
        }
        NpcPool_FreeBlock(mgr->cooldown_tables[slot_idx]);
    }
    if (mgr->shared_handle)
        NpcSharedHandle_Release(&mgr->shared_handle);
    return mgr;
}
