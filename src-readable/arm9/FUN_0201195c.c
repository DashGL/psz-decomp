// FUN_0201195c - readable. matched: src/arm9/FUN_0201195c.c
/* Return non-zero if a sound fader has completed its fade duration. */
#include <psz_sdk_arm.h>

s32 NNSi_SndFaderIsFinished(NnsSndFader *fader)
{
    return fader->counter >= fader->frame;
}
