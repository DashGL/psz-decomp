// FUN_02078c80 - readable. matched: src/arm9/FUN_02078c80.c
/* Clear pending story event flags and quest mode state, optionally clearing party busy bits. */
#include <psz_quest_data.h>

void StoryFlags_ClearSession(int clear_party)
{
    int slot_idx;

    g_StoryFlags.pending_a_flags = 0;
    QuestMode_Reset(&g_QuestModeState);
    if (clear_party)
        for (slot_idx = 0; slot_idx < QUEST_PARTY_MAX; slot_idx++)
            g_PartyQuestFlags[slot_idx] &= ~QUEST_PARTY_FLAG_BUSY_BIT;
}
