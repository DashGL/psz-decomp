// FUN_02077c98 - readable. matched: src/arm9/FUN_02077c98.c
/* Read the first word of a slot in the quest tracker's currently active objective bank. */
#include <psz_gameplay_v3.h>

u32 QuestTracker_GetBankSlotFirst(QuestTrackerObj *tracker, u32 slot_idx)
{
    return tracker->bank_data.banks[tracker->active_bank].slots[slot_idx].first;
}
