// FUN_02077ad0 - readable. matched: src/arm9/FUN_02077ad0.c
/* Clear the state bits on every quest tracker objective entry matching obj_key. */
#include <psz_quest_data.h>

void QuestTracker_ClearObjectiveState(QuestTracker *tracker, u32 obj_key)
{
    int obj_idx;

    for (obj_idx = 0; obj_idx < tracker->objective_count; obj_idx++)
        if (tracker->objectives[obj_idx].key == obj_key)
            tracker->objectives[obj_idx].attr.flags &= ~QUEST_OBJ_STATE_MASK;
}
