// FUN_02077e84 - readable. matched: src/arm9/FUN_02077e84.c
/* Set the quest tracker lock flag. */
#include <psz_quest_data.h>

void QuestTracker_SetLockFlag(QuestTracker *tracker)
{
    tracker->lock_flag = 1;
}
