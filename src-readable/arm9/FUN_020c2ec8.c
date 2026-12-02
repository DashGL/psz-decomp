// FUN_020c2ec8 - readable. matched: src/arm9/FUN_020c2ec8.c
/* Step a screen channel's brightness toward neutral (0) by up to 4 units per frame. */
#include <psz_engine_v5.h>

s32 ScreenFade_StepIn(s32 chan_idx)
{
    s32 stepped;

    if (chan_idx < 0 || chan_idx > FADE_CHANNEL_COUNT - 1)
        return 0;
    stepped = 0;
    if (g_FadeModeTable[chan_idx] == FADE_MODE_IN) {
        s8 brightness = ScreenFade_GetBrightness(chan_idx);

        if (!brightness) {
            g_FadeModeTable[chan_idx] = FADE_MODE_AUTO;
            ScreenFade_SetBrightness(chan_idx, 0);
        } else {
            s8 delta;

            if (brightness < 0) {
                if (brightness <= -FADE_STEP_SIZE)
                    delta = FADE_STEP_SIZE;
                else
                    delta = -brightness;
            } else {
                if (brightness >= FADE_STEP_SIZE)
                    delta = -FADE_STEP_SIZE;
                else
                    delta = -brightness;
            }
            brightness += delta;
            stepped = ScreenFade_SetBrightness(chan_idx, brightness);
        }
    }
    return stepped;
}
