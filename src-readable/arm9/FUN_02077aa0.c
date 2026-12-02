// FUN_02077aa0 - readable. matched: src/arm9/FUN_02077aa0.c
/* Mark every quest tracker objective entry matching obj_key as completed. */
#include <psz_quest_data.h>

void QuestTracker_MarkObjectiveDone(QuestTracker *tracker, u32 obj_key)
{
    int obj_idx;

    for (obj_idx = 0; obj_idx < tracker->objective_count; obj_idx++)
        if (tracker->objectives[obj_idx].key == obj_key)
            tracker->objectives[obj_idx].attr.bits.state = QUEST_OBJ_STATE_DONE;
}
