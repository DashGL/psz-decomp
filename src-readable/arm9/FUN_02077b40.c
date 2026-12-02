// FUN_02077b40 - readable. matched: src/arm9/FUN_02077b40.c
/* Copy the quest tracker's 33-word objective block and trailing word into an output snapshot. */
#include <psz_gameplay_v3.h>

void QuestTracker_CopyObjectives(QuestTrackerObj *tracker, QuestObjectiveSnapshot *out_snap)
{
    out_snap->block = tracker->objectives;
    out_snap->extra_word = tracker->objective_extra;
}
