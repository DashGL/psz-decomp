// FUN_02078310 - readable. matched: src/arm9/FUN_02078310.c
/* Return a pointer to the pending primary story event record, or NULL if none is queued. */
#include <psz_quest_data.h>

QuestEventRecord *StoryFlags_PeekPendingEvent(void)
{
    if (g_StoryFlagsAlias.pending_a_flags & QUEST_STORY_EVENT_QUEUED)
        return &g_StoryEventSlotA;
    return 0;
}
