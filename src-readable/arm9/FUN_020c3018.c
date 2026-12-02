// FUN_020c3018 - readable. matched: src/arm9/FUN_020c3018.c
/* Set master brightness [-16, +16] for main screen, sub screen, or both screens. */
#include <psz_engine.h>

s32 ScreenFade_SetBrightness(s32 screen, s32 amount)
{
    if (amount >= SCREEN_FADE_BRIGHT_MIN && amount <= SCREEN_FADE_BRIGHT_MAX) {
        switch (screen) {
        case SCREEN_FADE_MODE_MAIN:
            GXx_SetMasterBrightness(REG_MASTER_BRIGHT_MAIN_PTR, amount);
            break;
        case SCREEN_FADE_MODE_SUB:
            GXx_SetMasterBrightness(REG_MASTER_BRIGHT_SUB_PTR, amount);
            break;
        case SCREEN_FADE_MODE_BOTH:
            GXx_SetMasterBrightness(REG_MASTER_BRIGHT_SUB_PTR, amount);
            GXx_SetMasterBrightness(REG_MASTER_BRIGHT_MAIN_PTR, amount);
            break;
        }
        return 1;
    }
    return 0;
}
