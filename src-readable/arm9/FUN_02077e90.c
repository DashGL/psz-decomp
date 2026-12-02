// FUN_02077e90 - readable. matched: src/arm9/FUN_02077e90.c
/* Clear the quest tracker abort flag. */
#include <psz_quest_data.h>

void QuestTracker_ClearAbortFlag(QuestTracker *tracker)
{
    tracker->abort_flag = 0;
}
