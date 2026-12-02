// FUN_020118d0 - readable. matched: src/arm9/FUN_020118d0.c
/* Zero-initialize a sound fader's origin, target, counter, and frame duration. */
#include <psz_sdk_arm.h>

void NNSi_SndFaderInit(NnsSndFader *fader)
{
    fader->target = 0;
    fader->origin = 0;
    fader->frame = 0;
    fader->counter = 0;
}
