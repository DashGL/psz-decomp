// FUN_02097d5c - readable. matched: src/arm9/FUN_02097d5c.c
/* Destroy an NPC member's actor and behavior slots and optionally free its cooldown table allocation. */
#include <psz_ui_v6.h>

void NpcPartyAi_ReleaseMemberSlot(NpcPartySlotBank *bank, NpcSlotDesc *slot_desc, s32 free_cooldown)
{
    if (slot_desc->slot_idx >= 0 && slot_desc->slot_idx < NPC_PARTY_MEMBER_CAP) {
        void *slot_ptr = bank->actor_slots[slot_desc->slot_idx];
        if (slot_ptr) {
            if (slot_ptr) {
                UiV6_NpcActorSlotDtor(slot_ptr);
                psz_delete(slot_ptr);
            }
            bank->actor_slots[slot_desc->slot_idx] = 0;
        }
        slot_ptr = bank->behavior_slots[slot_desc->slot_idx];
        if (slot_ptr) {
            if (slot_ptr) {
                UiV6_NpcBehaviorSlotDtor(slot_ptr);
                psz_delete(slot_ptr);
            }
            bank->behavior_slots[slot_desc->slot_idx] = 0;
        }
        bank->target_refs[slot_desc->slot_idx].target_id = -1;
        bank->target_refs[slot_desc->slot_idx].state_val = 0;
        if (free_cooldown && bank->cooldown_tables[slot_desc->slot_idx]) {
            UiV6_NpcCooldownTableFree(bank->cooldown_tables[slot_desc->slot_idx]);
            bank->cooldown_tables[slot_desc->slot_idx] = 0;
        }
    }
}
