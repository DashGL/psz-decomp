// FUN_02078294 - readable. matched: src/arm9/FUN_02078294.c
/* Queue a primary story event record into slot A and mark it pending. */
#include <psz_quest_data.h>

void StoryFlags_QueueEventA(QuestEventRecord *rec)
{
    QuestEventRecord_Copy(&g_StoryEventSlotA, rec);
    g_StoryFlagsAlias.pending_a_flags |= QUEST_STORY_EVENT_QUEUED;
}
