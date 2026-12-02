// FUN_020c2e14 - readable. matched: src/arm9/FUN_020c2e14.c
/* Return 1 if fade channel is within [0, 2] and currently idle, else 0. */
#include <psz_engine.h>

s32 ScreenFade_IsChannelIdle(s32 channel)
{
    if (channel < 0 || channel > SCREEN_FADE_MODE_SUB)
        return 0;
    if (!g_ScreenFadeStates_D[channel])
        return 1;
    return 0;
}
