// FUN_020c3064 - readable. matched: src/arm9/FUN_020c3064.c
/* Snap a valid fade channel to full white (+16), clear its fade state, and mark it white. */
#include <psz_engine.h>

void ScreenFade_SnapToWhite(s32 channel)
{
    if (channel >= SCREEN_FADE_MODE_BOTH && channel <= SCREEN_FADE_MODE_SUB) {
        ScreenFade_SetBrightness(channel, SCREEN_FADE_BRIGHT_MAX);
        g_ScreenFadeStates_Data[channel] = SCREEN_FADE_STATE_IDLE;
        g_ScreenFadeCompanion[channel] = SCREEN_FADE_COMPANION_WHITE;
    }
}
