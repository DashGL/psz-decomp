// FUN_020c2e90 - readable. matched: src/arm9/FUN_020c2e90.c
/* Infer default fade mode and direction from the current screen brightness level. */
#include <psz_engine_v5.h>

void ScreenFade_DetectDefaultMode(s32 *out_mode, s32 *out_dir, s32 chan_idx)
{
    s32 cur_level = ScreenFade_GetBrightnessRaw(chan_idx);

    switch (cur_level) {
    case FADE_BRIGHTNESS_MIN:
        *out_mode = FADE_MODE_IN;
        *out_dir = FADE_DIR_BLACK;
        break;
    case FADE_BRIGHTNESS_MAX:
        *out_mode = FADE_MODE_IN;
        *out_dir = FADE_DIR_WHITE;
        break;
    case 0:
        *out_mode = FADE_MODE_OUT;
        break;
    }
}
