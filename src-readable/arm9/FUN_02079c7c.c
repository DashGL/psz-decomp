// FUN_02079c7c - readable. matched: src/arm9/FUN_02079c7c.c
/* Synchronize the quest party HUD indicator for all active party slots from the slot bitmask. */
#include <psz_quest_data.h>

void QuestPartyHud_SyncAll(QuestPartyHud *hud)
{
    u32 active_mask = *hud->slot_mask_ptr;
    int slot_idx;

    for (slot_idx = 0; slot_idx < QUEST_PARTY_MAX; slot_idx++) {
        u32 slot_bit = 0;
        u32 hud_state = PartyMgr_GetSlotHudState(slot_idx);
        if (hud_state == 1u || hud_state == 2u) {
            slot_bit |= 1u << slot_idx;
            if (active_mask & slot_bit)
                QuestPartyHud_UpdateSlot(hud, slot_idx, 1);
            else
                QuestPartyHud_UpdateSlot(hud, slot_idx, 0);
        }
    }
}
