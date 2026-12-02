// FUN_020c2d5c - readable. matched: src/arm9/FUN_020c2d5c.c
/* Set both main and sub screen brightness to full white (+16) and clear all 3 fade channels. */
#include <psz_engine.h>

void ScreenFade_Init(void)
{
    s8 chan;

    GXx_SetMasterBrightness(REG_MASTER_BRIGHT_MAIN_PTR, SCREEN_FADE_BRIGHT_MAX);
    GXx_SetMasterBrightness(REG_MASTER_BRIGHT_SUB_PTR, SCREEN_FADE_BRIGHT_MAX);
    for (chan = 0; chan < SCREEN_FADE_CHANNEL_COUNT; chan++)
        g_ScreenFadeStates_D[chan] = SCREEN_FADE_STATE_IDLE;
}
