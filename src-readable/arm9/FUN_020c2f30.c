// FUN_020c2f30 - readable. matched: src/arm9/FUN_020c2f30.c
/* Step a screen channel's brightness toward black (-16) or white (+16) by up to 4 units per frame. */
#include <psz_engine_v5.h>

s32 ScreenFade_StepOut(s32 chan_idx)
{
    s32 stepped;

    if (chan_idx < 0 || chan_idx > FADE_CHANNEL_COUNT - 1)
        return 0;
    stepped = 0;
    if (g_FadeModeTable[chan_idx] == FADE_MODE_OUT) {
        s8 brightness = ScreenFade_GetBrightness(chan_idx);

        if (g_FadeDirTable[chan_idx] == FADE_DIR_BLACK) {
            if (brightness > FADE_BRIGHTNESS_MIN) {
                s8 delta = FADE_BRIGHTNESS_MIN - brightness;

                if (delta <= -FADE_STEP_SIZE)
                    delta = -FADE_STEP_SIZE;
                brightness += delta;
                stepped = ScreenFade_SetBrightness(chan_idx, brightness);
            } else {
                g_FadeModeTable[chan_idx] = FADE_MODE_AUTO;
                ScreenFade_SetBrightness(chan_idx, FADE_BRIGHTNESS_MIN);
            }
        } else {
            if (brightness < FADE_BRIGHTNESS_MAX) {
                s8 delta = FADE_BRIGHTNESS_MAX - brightness;

                if (delta >= FADE_STEP_SIZE)
                    delta = FADE_STEP_SIZE;
                brightness += delta;
                stepped = ScreenFade_SetBrightness(chan_idx, brightness);
            } else {
                g_FadeModeTable[chan_idx] = FADE_MODE_AUTO;
                ScreenFade_SetBrightness(chan_idx, FADE_BRIGHTNESS_MAX);
            }
        }
    }
    return stepped;
}
