// FUN_02011944 - readable. matched: src/arm9/FUN_02011944.c
/* Advance a sound fader by one frame while its counter has not yet reached its target duration. */
#include <psz_sdk_arm.h>

void NNSi_SndFaderUpdate(NnsSndFader *fader)
{
    if (fader->counter < fader->frame)
        fader->counter++;
}
