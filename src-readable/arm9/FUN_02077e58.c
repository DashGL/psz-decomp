// FUN_02077e58 - readable. matched: src/arm9/FUN_02077e58.c
/* Consume and clear the quest tracker signal A word. */
#include <psz_quest_data.h>

u32 QuestTracker_ConsumeSignalA(QuestTracker *tracker)
{
    u32 prev_signal = tracker->signal_a;

    tracker->signal_a = 0;
    return prev_signal;
}
