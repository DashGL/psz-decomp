// FUN_020bbea4 - readable. matched: src/arm9/FUN_020bbea4.c
/* Poll DS keypad state, compute trigger/release/repeat masks, and clear inputs when lid is closed. */
#include "psz_upper_v7.h"

void Keypad_PollAndUpdateRepeat(void)
{
    if (UPPER7_IS_LID_CLOSED_VOL()) {
        s32 btn_idx;
        g_KeypadState.prev = 0;
        g_KeypadState.rel = 0;
        g_KeypadState.trig = 0;
        g_KeypadState.cur = 0;
        {
            u16 init_delay = g_KeypadState.delay;
            for (btn_idx = 0; btn_idx < UPPER_KEYPAD_BUTTON_COUNT; btn_idx++)
                g_KeypadRepeatTimers[btn_idx] = init_delay;
        }
    } else {
        s32 key_idx, cur_mask, prev_mask, changed_mask;
        u16 bit_mask;
        u16 rep_delay, rep_rate;
        g_KeypadState.cur = Keypad_ReadRawMask();
        cur_mask = g_KeypadState.cur;
        prev_mask = g_KeypadState.prev;
        changed_mask = cur_mask ^ prev_mask;
        g_KeypadState.trig = cur_mask & changed_mask;
        g_KeypadState.rel = prev_mask & changed_mask;
        g_KeypadState.prev = cur_mask;
        g_KeypadState.rep = g_KeypadState.trig;
        rep_delay = g_KeypadState.delay;
        rep_rate = g_KeypadState.rate;
        for (key_idx = 0; key_idx < UPPER_KEYPAD_BUTTON_COUNT; key_idx++) {
            bit_mask = UPPER7_TO_U16(1 << key_idx);
            if (cur_mask & bit_mask)
                g_KeypadRepeatTimers[key_idx]--;
            else
                g_KeypadRepeatTimers[key_idx] = rep_delay;
            if (g_KeypadRepeatTimers[key_idx] == 0) {
                g_KeypadState.rep |= bit_mask;
                g_KeypadRepeatTimers[key_idx] = rep_rate;
            }
        }
    }
}
