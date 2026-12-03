// FUN_0201e17c - readable. matched: src/arm9/FUN_0201e17c.c
/* Sample and linearly interpolate a fractional-frame NNS_G3d joint translation track. */
#define FA_SELF_0201E17C
#include "psz_arm9_final_a.h"

void FaG3d_GetTransDataInterp(s32 *out_val, s32 frame, const u32 *track, const FaG3dResJntAnm *res_anm)
{
    u32 sample_base = FA_U32(res_anm) + track[1];
    u32 frame_idx = FA_U32(frame >> 12);
    u32 last_frame = res_anm->num_frame - 1u;
    u32 flags = track[0];

    if (last_frame == frame_idx) {
        if (flags & 0xc0000000u) {
            if (flags & 0x40000000u)
                frame_idx = (frame_idx & 1) + (frame_idx >> 1);
            else
                frame_idx = (frame_idx & 3) + (frame_idx >> 2);
        }
        if (res_anm->flag & 2) {
            s32 frac = frame & 0xfff;
            s32 v0, v1;
            if (flags & 0x20000000u) {
                v0 = *FA_CFX16_PTR(sample_base + frame_idx * 2);
                v1 = *FA_CFX16_PTR(sample_base);
            } else {
                v0 = *FA_CFX32_PTR(sample_base + frame_idx * 4);
                v1 = *FA_CFX32_PTR(sample_base);
            }
            *out_val = v0 + ((frac * (v1 - v0)) >> 12);
        } else {
            s32 v0;
            if (flags & 0x20000000u)
                v0 = *FA_CFX16_PTR(sample_base + frame_idx * 2);
            else
                v0 = *FA_CFX32_PTR(sample_base + frame_idx * 4);
            *out_val = v0;
        }
        return;
    }

    {
        int step, step_shift;
        s32 v0, v1;

        do {
            if (flags & 0xc0000000u) {
                u32 last_interp = (flags & 0x1fff0000u) >> 16;
                if (flags & 0x40000000u) {
                    if (frame_idx >= last_interp)
                        frame_idx = last_interp >> 1;
                    else {
                        frame_idx >>= 1;
                        frame &= 0x1fff;
                        step = 2;
                        step_shift = 1;
                        break;
                    }
                } else {
                    if (frame_idx >= last_interp)
                        frame_idx = (frame_idx & 3) + (frame_idx >> 2);
                    else {
                        frame_idx >>= 2;
                        frame &= 0x3fff;
                        step = 4;
                        step_shift = 2;
                        break;
                    }
                }
            }
            frame &= 0xfff;
            step = 1;
            step_shift = 0;
        } while (0);

        if (flags & 0x20000000u) {
            v0 = *(FA_CFX16_PTR(sample_base) + frame_idx);
            v1 = *(FA_CFX16_PTR(sample_base) + frame_idx + 1);
        } else {
            v0 = *FA_CFX32_PTR(sample_base + frame_idx * 4);
            v1 = *FA_CFX32_PTR(sample_base + frame_idx * 4 + 4);
        }
        *out_val = (v0 * step + (((v1 - v0) * frame) >> 12)) >> step_shift;
    }
}
