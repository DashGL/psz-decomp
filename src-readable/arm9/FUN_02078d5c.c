// FUN_02078d5c - readable. matched: src/arm9/FUN_02078d5c.c
/* Return the registered quest slot pointer for slot_idx (0..3), or NULL if out of range. */
#include <psz_quest_data.h>

void *QuestSlotRegistry_Get(int slot_idx)
{
    if (slot_idx >= 0 && slot_idx < QUEST_PARTY_MAX)
        return g_QuestSlotRegistryData[slot_idx];
    return 0;
}
