// FUN_020c2fc8 - readable. matched: src/arm9/FUN_020c2fc8.c
/* Query the signed master brightness level for main, sub, or both synchronized screens. */
#include <psz_engine_v3.h>

s32 Display_GetMasterBrightness(s32 screen_mode)
{
    switch (screen_mode) {
    case DISPLAY_SCREEN_MAIN:
        return ENG3_BRIGHT_S8(GX_GetMasterBrightnessReg(REG_MAIN_MASTER_BRIGHT));
    case DISPLAY_SCREEN_SUB:
        return ENG3_BRIGHT_S8(GX_GetMasterBrightnessReg(REG_SUB_MASTER_BRIGHT));
    case DISPLAY_SCREEN_BOTH:
        GX_SetMasterBrightnessReg(REG_SUB_MASTER_BRIGHT, GX_GetMasterBrightnessReg(REG_MAIN_MASTER_BRIGHT));
        return ENG3_BRIGHT_S8(GX_GetMasterBrightnessReg(REG_MAIN_MASTER_BRIGHT));
    default:
        return 0;
    }
}
