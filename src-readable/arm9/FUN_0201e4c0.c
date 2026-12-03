// FUN_0201e4c0 - readable. matched: src/arm9/FUN_0201e4c0.c
/* Sample and linearly interpolate a fractional-frame NNS_G3d joint scale and inverse-scale pair. */
#define FA_SELF_0201E4C0
#include "psz_arm9_final_a.h"

void FaG3d_GetScaleDataInterp(unsigned int *out_pair, int frame, unsigned int *track, unsigned int res_anm)
{
    unsigned int sample_base = res_anm + track[1];
    unsigned int idx = FA_UINT(frame >> 12);
    unsigned int last_frame = FA_U16_AT(res_anm, 4) - 1u;
    unsigned int flags = track[0];
    unsigned int next_idx, frac = FA_UINT(frame), limit, step_mult, step_shift, sx0, sy0, sx1, sy1;

    do {
        if (last_frame == idx) {
            if (flags & 0xc0000000u) {
                if (flags & 0x40000000u)
                    idx = (idx & 1) + (idx >> 1);
                else
                    idx = (idx & 3) + (idx >> 2);
            }
            if (FA_U32_AT(res_anm, 8) & 2)
                next_idx = 0;
            else {
                if (flags & 0x20000000u) {
                    const FaG3dFx16Pair *pairs = FA_CFX16_PAIR_PTR(sample_base);
                    out_pair[0] = pairs[idx].a;
                    out_pair[1] = pairs[idx].b;
                } else {
                    const FaG3dFx32Pair *pairs = FA_CFX32_PAIR_PTR(sample_base);
                    out_pair[0] = pairs[idx].a;
                    out_pair[1] = pairs[idx].b;
                }
                return;
            }
        } else if (flags & 0xc0000000u) {
            limit = (flags & 0x1fff0000u) >> 16;
            if (flags & 0x40000000u) {
                if (idx >= limit) {
                    idx = limit >> 1;
                    next_idx = idx + 1;
                } else {
                    idx >>= 1;
                    next_idx = idx + 1;
                    frac &= 8191;
                    step_mult = 2;
                    step_shift = 1;
                    break;
                }
            } else {
                if (idx >= limit) {
                    idx = (idx & 3) + (idx >> 2);
                    next_idx = idx + 1;
                } else {
                    idx >>= 2;
                    next_idx = idx + 1;
                    frac &= 16383;
                    step_mult = 4;
                    step_shift = 2;
                    break;
                }
            }
        } else
            next_idx = idx + 1;
        frac &= 4095;
        step_mult = 1;
        step_shift = 0;
    } while (0);

    if (flags & 0x20000000u) {
        sx0 = FA_S16_DEREF(sample_base + idx * 4);
        sy0 = FA_S16_DEREF(sample_base + idx * 4 + 2);
        sx1 = FA_S16_DEREF(sample_base + next_idx * 4);
        sy1 = FA_S16_DEREF(sample_base + next_idx * 4 + 2);
    } else {
        sx0 = FA_U32_DEREF(sample_base + idx * 8);
        sy0 = FA_U32_DEREF(sample_base + idx * 8 + 4);
        sx1 = FA_U32_DEREF(sample_base + next_idx * 8);
        sy1 = FA_U32_DEREF(sample_base + next_idx * 8 + 4);
    }
    out_pair[0] = FA_INT(sx0 * step_mult + FA_UINT(FA_INT(frac * (sx1 - sx0)) >> 12)) >> step_shift;
    out_pair[1] = FA_INT(sy0 * step_mult + FA_UINT(FA_INT(frac * (sy1 - sy0)) >> 12)) >> step_shift;
}
