// FUN_020bbe44 - readable. matched: src/arm9/FUN_020bbe44.c
/* Sample hardware buttons and initialize PadState repeat timers and lock state. */
#include <psz_engine.h>

void Pad_Init(void)
{
    u16 keys = Pad_ReadHardwareKeys();
    s32 btn;

    g_PadState_DAT.held = keys;
    g_PadState_DAT.triggered = keys;
    g_PadState_DAT.repeated = keys;
    g_PadState_DAT.released = keys;
    g_PadState_DAT.held_now = keys;
    g_PadState_DAT.repeat_delay = PAD_REPEAT_DELAY;
    g_PadState_DAT.repeat_rate = PAD_REPEAT_RATE;
    for (btn = 0; btn < PAD_BUTTON_COUNT; btn++)
        g_PadRepeatTimers[btn] = PAD_REPEAT_DELAY;
    g_PadState_DAT.locked = 0;
}
