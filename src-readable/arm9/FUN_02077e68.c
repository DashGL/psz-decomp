// FUN_02077e68 - readable. matched: src/arm9/FUN_02077e68.c
/* Consume and clear the quest tracker signal C word. */
#include <psz_quest_data.h>

u32 QuestTracker_ConsumeSignalC(QuestTracker *tracker)
{
    u32 prev_signal = tracker->signal_c;

    tracker->signal_c = 0;
    return prev_signal;
}
