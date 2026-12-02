// FUN_020782e8 - readable. matched: src/arm9/FUN_020782e8.c
/* Pop the pending primary story event record into out_rec and clear its queued flag. */
#include <psz_quest_data.h>

int StoryFlags_PopPendingEvent(QuestEventRecord *out_rec)
{
    QuestEventRecord *queued = StoryFlags_PeekPendingEvent();

    if (queued) {
        QuestEventRecord_Copy(out_rec, queued);
        g_StoryFlagsAlias.pending_a_flags &= ~QUEST_STORY_EVENT_QUEUED;
        return 1;
    }
    return 0;
}
