// FUN_02077e48 - readable. matched: src/arm9/FUN_02077e48.c
/* Consume and clear the quest tracker signal B word. */
#include <psz_quest_data.h>

u32 QuestTracker_ConsumeSignalB(QuestTracker *tracker)
{
    u32 prev_signal = tracker->signal_b;

    tracker->signal_b = 0;
    return prev_signal;
}
