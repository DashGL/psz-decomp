// FUN_02077b00 - readable. matched: src/arm9/FUN_02077b00.c
/* Return 1 if any quest tracker objective entry matching obj_key has a non-zero state. */
#include <psz_quest_data.h>

int QuestTracker_IsObjectiveDone(QuestTracker *tracker, u32 obj_key)
{
    int obj_idx;

    for (obj_idx = 0; obj_idx < tracker->objective_count; obj_idx++)
        if (tracker->objectives[obj_idx].key == obj_key &&
            tracker->objectives[obj_idx].attr.bits.state)
            return 1;
    return 0;
}
