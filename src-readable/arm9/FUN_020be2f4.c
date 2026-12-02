// FUN_020be2f4 - readable. matched: src/arm9/FUN_020be2f4.c
/* Record the previous state byte and update current state when next_state differs. */
#include <psz_engine.h>

void WifiState_Transition(WifiStateTracker *tracker, s32 next_state)
{
    s32 prev_state = tracker->current;

    if (prev_state != next_state) {
        tracker->previous = prev_state;
        tracker->current = next_state;
    }
}
