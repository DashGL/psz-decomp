// FUN_02077c78 - readable. matched: src/arm9/FUN_02077c78.c
/* Write the first word of a slot in the quest tracker's currently active objective bank. */
#include <psz_gameplay_v3.h>

void QuestTracker_SetBankSlotFirst(QuestTrackerObj *tracker, u32 val, s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < QUEST_BANK_SLOT_COUNT)
        tracker->bank_data.banks[tracker->active_bank].slots[slot_idx].first = val;
}
