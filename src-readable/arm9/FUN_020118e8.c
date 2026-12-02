// FUN_020118e8 - readable. matched: src/arm9/FUN_020118e8.c
/* Begin a new linear fade from the fader's current value to a target over the given frame count. */
#include <psz_sdk_arm.h>

void NNSi_SndFaderSet(NnsSndFader *fader, s32 target_val, s32 frame_count)
{
    s32 cur_val = NNSi_SndFaderGet(fader);

    fader->origin = cur_val;
    fader->target = target_val;
    fader->frame = frame_count;
    fader->counter = 0;
}
