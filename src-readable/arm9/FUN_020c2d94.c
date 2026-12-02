// FUN_020c2d94 - readable. matched: src/arm9/FUN_020c2d94.c
/* Start a screen fade transition on channel 0..2, auto-selecting mode/direction when mode is 0. */
#include <psz_engine_v5.h>

s32 ScreenFade_Start(s32 chan_idx, s32 fade_mode, s32 fade_dir)
{
    if (chan_idx < 0 || chan_idx > FADE_CHANNEL_COUNT - 1)
        return 0;
    if (g_FadeModeResetTable[0])
        return 0;
    if (g_FadeModeTable[chan_idx] && fade_mode == FADE_MODE_AUTO)
        return 0;
    if (chan_idx == 0) {
        g_FadeModeResetTable[2] = 0;
        g_FadeModeResetTable[1] = 0;
        g_FadeDirResetTable[2] = fade_dir;
        g_FadeDirResetTable[1] = fade_dir;
    }
    if (fade_mode == FADE_MODE_AUTO)
        ScreenFade_DetectDefaultMode(&fade_mode, &fade_dir, chan_idx);
    g_FadeModeTable[chan_idx] = fade_mode;
    switch (fade_dir) {
    case FADE_DIR_BLACK:
    case FADE_DIR_WHITE:
        g_FadeDirTable[chan_idx] = ENG5_VOLATILE_READ_S32(fade_dir);
        break;
    }
    return 1;
}
