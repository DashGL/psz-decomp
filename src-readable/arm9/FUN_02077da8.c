// FUN_02077da8 - readable. matched: src/arm9/FUN_02077da8.c
/* Return the current sub-state word stored in the quest tracker. */
#include <psz_quest_data.h>

u32 QuestTracker_GetSubState(QuestTracker *tracker)
{
    return tracker->sub_state;
}
