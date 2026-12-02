// FUN_02077d90 - readable. matched: src/arm9/FUN_02077d90.c
/* Store the active quest identifier in the tracker and return the tracker pointer. */
#include <psz_quest_data.h>

QuestTracker *QuestTracker_SetActiveId(QuestTracker *tracker, u32 active_id)
{
    tracker->active_id = active_id;
    return tracker;
}
