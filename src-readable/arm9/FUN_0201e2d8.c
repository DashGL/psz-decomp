// FUN_0201e2d8 - readable. matched: src/arm9/FUN_0201e2d8.c
/* Sample an integer-frame NNS_G3d joint scale and inverse-scale pair with optional 2x or 4x decimation. */
#define FA_SELF_0201E2D8
#include "psz_arm9_final_a.h"

void FaG3d_GetScaleData(s32 *out_pair, s32 frame, const u32 *track, const u8 *res_anm)
{
    u32 frame_idx = FA_U32(frame >> 12);
    const u8 *samples = res_anm + track[1];
    u32 flags = track[0];
    u32 sub_idx, sample_idx, last_interp;

    do {
        if (!(flags & 0xc0000000u))
            sample_idx = frame_idx;
        else {
            last_interp = (flags & 0x1fff0000u) >> 16;
            if (flags & 0x40000000u) {
                if (frame_idx & 1) {
                    if (frame_idx > last_interp)
                        sample_idx = (last_interp >> 1) + 1;
                    else {
                        sample_idx = frame_idx >> 1;
                        break;
                    }
                } else
                    sample_idx = frame_idx >> 1;
            } else {
                if (frame_idx & 3) {
                    if (frame_idx > last_interp)
                        sample_idx = (last_interp >> 2) + (frame_idx & 3);
                    else if (frame_idx & 1) {
                        if (frame_idx & 2) {
                            sample_idx = frame_idx >> 2;
                            sub_idx = sample_idx + 1;
                        } else {
                            sub_idx = frame_idx >> 2;
                            sample_idx = sub_idx + 1;
                        }
                        {
                            s32 v0, v1;
                            if (flags & 0x20000000u) {
                                const FaG3dFx16Pair *pairs = FA_CFX16_PAIR_PTR(samples);
                                v0 = pairs[sub_idx].a;
                                v1 = pairs[sample_idx].a;
                                out_pair[0] = (v0 + (v0 << 1) + v1) >> 2;
                                v0 = pairs[sub_idx].b;
                                v1 = pairs[sample_idx].b;
                                out_pair[1] = (v0 + (v0 << 1) + v1) >> 2;
                            } else {
                                const FaG3dFx32Pair *pairs = FA_CFX32_PAIR_PTR(samples);
                                s64 weighted;
                                v0 = pairs[sub_idx].a;
                                v1 = pairs[sample_idx].a;
                                weighted = FA_S64(v0) * 3;
                                out_pair[0] = FA_S32((weighted + v1) >> 2);
                                v0 = pairs[sub_idx].b;
                                v1 = pairs[sample_idx].b;
                                weighted = FA_S64(v0) * 3;
                                out_pair[1] = FA_S32((weighted + v1) >> 2);
                            }
                        }
                        return;
                    } else {
                        sample_idx = frame_idx >> 2;
                        break;
                    }
                } else
                    sample_idx = frame_idx >> 2;
            }
        }
        if (flags & 0x20000000u) {
            const FaG3dFx16Pair *pairs = FA_CFX16_PAIR_PTR(samples);
            out_pair[0] = pairs[sample_idx].a;
            out_pair[1] = pairs[sample_idx].b;
        } else {
            const FaG3dFx32Pair *pairs = FA_CFX32_PAIR_PTR(samples);
            out_pair[0] = pairs[sample_idx].a;
            out_pair[1] = pairs[sample_idx].b;
        }
        return;
    } while (0);

    if (flags & 0x20000000u) {
        const FaG3dFx16Pair *pairs = FA_CFX16_PAIR_PTR(samples);
        out_pair[0] = (pairs[sample_idx].a + (pairs + sample_idx)[1].a) >> 1;
        out_pair[1] = (pairs[sample_idx].b + (pairs + sample_idx)[1].b) >> 1;
    } else {
        const FaG3dFx32Pair *pairs = FA_CFX32_PAIR_PTR(samples);
        out_pair[0] = (pairs[sample_idx].a + (pairs + sample_idx)[1].a) >> 1;
        out_pair[1] = (pairs[sample_idx].b + (pairs + sample_idx)[1].b) >> 1;
    }
}
