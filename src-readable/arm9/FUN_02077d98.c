// FUN_02077d98 - readable. matched: src/arm9/FUN_02077d98.c
/* Return the active quest identifier stored in the quest tracker. */
#include <psz_quest_data.h>

u32 QuestTracker_GetActiveId(QuestTracker *tracker)
{
    return tracker->active_id;
}
