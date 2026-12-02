// FUN_020c2e5c - readable. matched: src/arm9/FUN_020c2e5c.c
/* Step each active screen fade channel according to its fade-in or fade-out direction. */
#include <psz_engine.h>

void ScreenFade_Update(void)
{
    s8 chan;

    for (chan = 0; chan < SCREEN_FADE_CHANNEL_COUNT; chan++) {
        switch (g_ScreenFadeStates_D[chan]) {
        case SCREEN_FADE_STATE_IN:
            ScreenFade_StepIn(chan);
            break;
        case SCREEN_FADE_STATE_OUT:
            ScreenFade_StepOut(chan);
            break;
        }
    }
}
