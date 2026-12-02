// FUN_02077a84 - readable. matched: src/arm9/FUN_02077a84.c
/* Mark the quest tracker dirty flag so pending updates are processed. */
#include <psz_quest_data.h>

void QuestTracker_MarkDirty(QuestTracker *tracker)
{
    tracker->dirty_flag = 1;
}
