// FUN_0201ea6c - readable. matched: src/arm9/FUN_0201ea6c.c
/* Sample and linearly interpolate a fractional-frame NNS_G3d joint rotation matrix track. */
#define FA_SELF_0201EA6C
#include "psz_arm9_final_a.h"

#define FA_ROT_MIX(k) out_rot[k] = rot_a[k] * step + ((frac * (rot_b[k] - rot_a[k])) >> 12)

void FaG3d_GetRotDataInterp(int *out_rot, int frame, const u32 *track, const u8 *res_anm)
{
    u32 frame_idx, next_idx, flags, threshold;
    int frac, step;
    const u16 *samples = FA_ANM_TRACK_SAMPLES(res_anm, track[1]);
    const void *pivot_tbl = FA_ANM_PIVOT_PTR(res_anm);
    const void *packed_tbl = FA_ANM_PACKED_PTR(res_anm);
    int rot_a[9], rot_b[9];
    int needs_cross;

    frame_idx = FA_U32(frame >> 12);
    flags = track[0];

    do {
        if (frame_idx == FA_U32(FA_ANM_NUM_FRAME(res_anm) - 1)) {
            if (flags & 0xc0000000u) {
                if (flags & 0x40000000u)
                    frame_idx = (frame_idx & 1) + (frame_idx >> 1);
                else
                    frame_idx = (frame_idx & 3) + (frame_idx >> 2);
            }
            if (FA_ANM_FLAG(res_anm) & 2)
                next_idx = 0;
            else {
                if (FaG3d_DecodePackedRot(out_rot, pivot_tbl, packed_tbl, samples[frame_idx]))
                    FaG3d_CrossVec3Fx(out_rot, out_rot + 3, out_rot + 6);
                else
                    VEC_Normalize(FA_CVEC3_PTR(out_rot + 6), FA_VEC3_PTR(out_rot + 6));
                return;
            }
        } else if (flags & 0xc0000000u) {
            threshold = (flags & 0x1fff0000u) >> 16;
            if (flags & 0x40000000u) {
                if (frame_idx >= threshold) {
                    frame_idx = threshold >> 1;
                    next_idx = frame_idx + 1;
                } else {
                    frame_idx >>= 1;
                    next_idx = frame_idx + 1;
                    step = 2;
                    frac = frame & 8191;
                    break;
                }
            } else {
                if (frame_idx >= threshold) {
                    frame_idx = (frame_idx & 3) + (frame_idx >> 2);
                    next_idx = frame_idx + 1;
                } else {
                    frame_idx >>= 2;
                    next_idx = frame_idx + 1;
                    step = 4;
                    frac = frame & 16383;
                    break;
                }
            }
        } else
            next_idx = frame_idx + 1;
        frac = frame & 4095;
        step = 1;
    } while (0);

    needs_cross = 0;
    needs_cross |= FaG3d_DecodePackedRot(rot_a, pivot_tbl, packed_tbl, samples[frame_idx]);
    needs_cross |= FaG3d_DecodePackedRot(rot_b, pivot_tbl, packed_tbl, samples[next_idx]);
    FA_ROT_MIX(0); FA_ROT_MIX(1); FA_ROT_MIX(2);
    FA_ROT_MIX(3); FA_ROT_MIX(4); FA_ROT_MIX(5);
    VEC_Normalize(FA_CVEC3_PTR(out_rot), FA_VEC3_PTR(out_rot));
    VEC_Normalize(FA_CVEC3_PTR(out_rot + 3), FA_VEC3_PTR(out_rot + 3));
    if (!needs_cross) {
        FA_ROT_MIX(6); FA_ROT_MIX(7); FA_ROT_MIX(8);
        VEC_Normalize(FA_CVEC3_PTR(out_rot + 6), FA_VEC3_PTR(out_rot + 6));
    } else
        FaG3d_CrossVec3Fx(out_rot, out_rot + 3, out_rot + 6);
}
