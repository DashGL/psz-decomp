// FUN_02078244 - readable. matched: src/arm9/FUN_02078244.c
/* Queue a secondary story event record into slot B and mark it pending. */
#include <psz_quest_data.h>

void StoryFlags_QueueEventB(QuestEventRecord *rec)
{
    u16 cur_flags;

    QuestEventRecord_Copy(&g_StoryEventSlotB, rec);
    g_StoryFlags.event_b_extra = rec->extra_word;
    cur_flags = g_StoryFlags.pending_b_flags;
    g_StoryFlags.pending_b_flags = cur_flags | QUEST_STORY_EVENT_QUEUED;
}
