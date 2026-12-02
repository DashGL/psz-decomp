// FUN_020c2e38 - readable. matched: src/arm9/FUN_020c2e38.c
/* Return 1 if any of the 3 screen fade channels is currently active, else 0. */
#include <psz_engine.h>

s32 ScreenFade_IsAnyActive(void)
{
    s8 chan;

    for (chan = 0; chan < SCREEN_FADE_CHANNEL_COUNT; chan++)
        if (g_ScreenFadeStates_Data[chan])
            return 1;
    return 0;
}
