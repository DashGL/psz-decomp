// FUN_02077e34 - readable. matched: src/arm9/FUN_02077e34.c
/* Store three quest reward parameters on the tracker and return the tracker pointer. */
#include <psz_gameplay_v3.h>

QuestTrackerObj *QuestTracker_SetRewardParams(QuestTrackerObj *tracker, u32 reward_a, u32 reward_b, u32 reward_c)
{
    tracker->reward_a = reward_a;
    tracker->reward_b = reward_b;
    tracker->reward_c = reward_c;
    return tracker;
}
