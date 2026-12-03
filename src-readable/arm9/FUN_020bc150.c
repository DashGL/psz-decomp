// FUN_020bc150 - readable. matched: src/arm9/FUN_020bc150.c
/* Poll DS touch panel state, update trigger/release/repeat flags, and reset when lid is closed. */
#include "psz_upper_v7.h"

void Touch_PollAndUpdateState(void)
{
    UpperTouchSample sample;
    if (UPPER7_IS_LID_CLOSED()) {
        g_TouchState.repeated = 0;
        g_TouchState.prev_touch = 0;
        g_TouchState.released = 0;
        g_TouchState.triggered = 0;
        g_TouchRepeatCounter = UPPER_TOUCH_REPEAT_DELAY;
        return;
    }
    Tp_GetCalibratedPoint(&sample);
    if (!UPPER7_VOLATILE_LOAD_U16(sample.touch) || !sample.valid) {
        g_TouchState.x = sample.x;
        g_TouchState.y = sample.y;
        g_TouchState.touch = sample.touch;
        g_TouchState.valid = sample.valid;
    }
    {
        s32 edge_flag = 0;
        u16 cur_touch = g_TouchState.touch;
        if (cur_touch && !g_TouchState.prev_touch)
            edge_flag = 1;
        g_TouchState.triggered = edge_flag;
        edge_flag = UPPER7_BOOL_SELECT(!cur_touch && g_TouchState.prev_touch);
        g_TouchState.released = edge_flag;
        g_TouchState.prev_touch = cur_touch;
        g_TouchState.repeated = g_TouchState.triggered;
        if (cur_touch)
            g_TouchRepeatCounter--;
        else
            g_TouchRepeatCounter = UPPER_TOUCH_REPEAT_DELAY;
        if (g_TouchRepeatCounter == 0) {
            g_TouchState.repeated = 1;
            g_TouchRepeatCounter = UPPER_TOUCH_REPEAT_RATE;
        }
    }
}
