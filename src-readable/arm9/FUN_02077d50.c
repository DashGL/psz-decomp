// FUN_02077d50 - readable. matched: src/arm9/FUN_02077d50.c
/* Return the current status word from the quest tracker. */
#include <psz_quest_data.h>

u32 QuestTracker_GetStatus(QuestTracker *tracker)
{
    return tracker->status;
}
