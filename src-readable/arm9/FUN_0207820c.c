// FUN_0207820c - readable. matched: src/arm9/FUN_0207820c.c
/* Reset all story flags, pending slot IDs, session mode state, and party quest flags. */
#include <psz_quest_data.h>

void StoryFlags_ResetAll(void)
{
    int slot_idx;

    g_StoryFlags.pending_b_flags = 0;
    g_QuestPendingSlotIds.slot_b = QUEST_TRANSITION_NONE;
    g_StoryFlags.session_seq = 0;
    g_QuestPendingSlotIds.slot_a = QUEST_TRANSITION_NONE;
    StoryFlags_ClearSession(1);
    for (slot_idx = 0; slot_idx < QUEST_PARTY_MAX; slot_idx++)
        g_PartyQuestFlags[slot_idx] = 0;
}
