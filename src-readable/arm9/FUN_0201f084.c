// FUN_0201f084 - readable. matched: src/arm9/FUN_0201f084.c
/* Sample an NSBMA material alpha animation track at frame with constant, 1-, 2-, or 4-frame interpolation. */
#include "psz_sdk_arm_v4.h"

u16 NNSi_G3dAnmCalcMatAlpha(const u8 *res_anm, u32 track_info, u32 frame)
{
    if (track_info & NNS_V4_G3D_MAT_ANM_CONST_FLAG)
        return SDK_V4_U16(track_info & 0xffffu);
    {
        const u8 *samples = res_anm + (track_info & 0xffffu);
        if (!(track_info & NNS_V4_G3D_MAT_ANM_STEP_MASK))
            return samples[frame];
        {
            u32 last_interp = (track_info & NNS_V4_G3D_MAT_ANM_LIMIT_MASK) >> NNS_V4_G3D_MAT_ANM_LIMIT_SHIFT;
            if (track_info & NNS_V4_G3D_MAT_ANM_STEP2_FLAG) {
                if (frame & 1) {
                    if (frame > last_interp)
                        return (samples + (last_interp >> 1))[1];
                    return SDK_V4_U16((samples[frame >> 1] + (samples + (frame >> 1))[1]) >> 1);
                }
                return samples[frame >> 1];
            }
            {
                u32 sub_step = frame & 3;
                if (sub_step) {
                    if (frame > last_interp)
                        return (samples + (last_interp >> 2))[sub_step];
                    if (frame & 1) {
                        u32 near_idx, sample_a, sample_b;
                        if (frame & 2) {
                            frame >>= 2;
                            near_idx = frame + 1;
                        } else {
                            near_idx = frame >> 2;
                            frame = near_idx + 1;
                        }
                        sample_a = samples[near_idx];
                        sample_b = samples[frame];
                        sample_a = sample_a * 3;
                        return SDK_V4_U16((sample_a + sample_b) >> 2);
                    }
                    return SDK_V4_U16((samples[frame >> 2] + (samples + (frame >> 2))[1]) >> 1);
                }
                return samples[frame >> 2];
            }
        }
    }
}
