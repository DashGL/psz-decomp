// FUN_02077e78 - readable. matched: src/arm9/FUN_02077e78.c
/* Clear the quest tracker lock flag. */
#include <psz_quest_data.h>

void QuestTracker_ClearLockFlag(QuestTracker *tracker)
{
    tracker->lock_flag = 0;
}
