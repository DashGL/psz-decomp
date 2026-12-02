// FUN_02077cc8 - readable. matched: src/arm9/FUN_02077cc8.c
/* Return the stored value from a quest tracker bank/slot pair. */
#include <psz_quest_data.h>

u32 QuestTracker_GetBankSlotValue(QuestTracker *tracker, int bank_idx, int slot_idx)
{
    return tracker->banks[bank_idx][slot_idx].value;
}
