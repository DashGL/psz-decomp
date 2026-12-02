// FUN_02078d90 - readable. matched: src/arm9/FUN_02078d90.c
/* Unregister entry from quest slot slot_idx if the slot currently holds that entry. */
#include <psz_quest_data.h>

void QuestSlotRegistry_Unregister(void *entry, int slot_idx)
{
    if (slot_idx >= 0 && slot_idx < QUEST_PARTY_MAX && entry == g_QuestSlotRegistryAlias[slot_idx])
        g_QuestSlotRegistryAlias[slot_idx] = 0;
}
