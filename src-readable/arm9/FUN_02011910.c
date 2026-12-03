// FUN_02011910 - readable. matched: src/arm9/FUN_02011910.c
/* Evaluate the linearly interpolated value of a NitroSystem sound fader at its current frame. */
#include <psz_sdk_arm_v2.h>

u32 NNSi_SndFaderGet(NnsV2SndFader *fader)
{
    s32 total_frames = fader->frame;
    s32 cur_frame = fader->counter;
    u32 origin_val;
    u32 target_val;

    if (cur_frame >= total_frames)
        return NNS_V2_U32(fader->target);
    origin_val = NNS_V2_U32(fader->origin);
    target_val = NNS_V2_U32(fader->target);
    return origin_val + NNS_V2_U32(CRT_DivS32(NNS_V2_S32((target_val - origin_val) * NNS_V2_U32(cur_frame)), total_frames));
}
