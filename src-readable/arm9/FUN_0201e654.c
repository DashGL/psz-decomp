// FUN_0201e654 - readable. matched: src/arm9/FUN_0201e654.c
/* Sample an integer-frame NNS_G3d joint rotation matrix track with optional 2x or 4x decimation. */
#define FA_SELF_0201E654
#include "psz_arm9_final_a.h"

void FaG3d_GetRotData(int *out_rot, int frame, const u32 *track, const u8 *res_anm)
{
    u32 flags = track[0];
    u32 frame_idx = FA_U32(frame >> 12);
    const u16 *samples = FA_ANM_TRACK_SAMPLES(res_anm, track[1]);
    const void *pivot_tbl = FA_ANM_PIVOT_PTR(res_anm);
    const void *packed_tbl = FA_ANM_PACKED_PTR(res_anm);
    u32 threshold, first_idx, second_idx;

    do {
        if (flags & 0xc0000000u) {
            threshold = (flags & 0x1fff0000u) >> 16;
            if (flags & 0x40000000u) {
                if (frame_idx & 1) {
                    if (frame_idx > threshold) {
                        frame_idx = (threshold >> 1) + 1;
                        break;
                    }
                    first_idx = frame_idx >> 1;
                } else {
                    frame_idx >>= 1;
                    break;
                }
            } else {
                if (frame_idx & 3) {
                    if (frame_idx > threshold) {
                        frame_idx = (frame_idx & 3) + (threshold >> 2);
                        break;
                    }
                    if (frame_idx & 1) {
                        int other_rot[9];
                        int needs_cross = 0;
                        if (frame_idx & 2) {
                            second_idx = frame_idx >> 2;
                            first_idx = second_idx + 1;
                        } else {
                            first_idx = frame_idx >> 2;
                            second_idx = first_idx + 1;
                        }
                        needs_cross |= FaG3d_DecodePackedRot(out_rot, pivot_tbl, packed_tbl, samples[first_idx]);
                        needs_cross |= FaG3d_DecodePackedRot(other_rot, pivot_tbl, packed_tbl, samples[second_idx]);
                        out_rot[0] = out_rot[0] * 3 + other_rot[0];
                        out_rot[1] = out_rot[1] * 3 + other_rot[1];
                        out_rot[2] = out_rot[2] * 3 + other_rot[2];
                        out_rot[3] = out_rot[3] * 3 + other_rot[3];
                        out_rot[4] = out_rot[4] * 3 + other_rot[4];
                        out_rot[5] = out_rot[5] * 3 + other_rot[5];
                        VEC_Normalize(FA_CVEC3_PTR(out_rot), FA_VEC3_PTR(out_rot));
                        VEC_Normalize(FA_CVEC3_PTR(out_rot + 3), FA_VEC3_PTR(out_rot + 3));
                        if (!needs_cross) {
                            out_rot[6] = out_rot[6] * 3 + other_rot[6];
                            out_rot[7] = out_rot[7] * 3 + other_rot[7];
                            out_rot[8] = out_rot[8] * 3 + other_rot[8];
                            VEC_Normalize(FA_CVEC3_PTR(out_rot + 6), FA_VEC3_PTR(out_rot + 6));
                        } else
                            FaG3d_CrossRotRow2(out_rot);
                        return;
                    }
                    first_idx = frame_idx >> 2;
                } else {
                    frame_idx >>= 2;
                    break;
                }
            }
            {
                int other_rot[9];
                int needs_cross = 0;
                needs_cross |= FaG3d_DecodePackedRot(out_rot, pivot_tbl, packed_tbl, samples[first_idx]);
                needs_cross |= FaG3d_DecodePackedRot(other_rot, pivot_tbl, packed_tbl, (samples + first_idx)[1]);
                out_rot[0] = out_rot[0] + other_rot[0];
                out_rot[1] = out_rot[1] + other_rot[1];
                out_rot[2] = out_rot[2] + other_rot[2];
                out_rot[3] = out_rot[3] + other_rot[3];
                out_rot[4] = out_rot[4] + other_rot[4];
                out_rot[5] = out_rot[5] + other_rot[5];
                VEC_Normalize(FA_CVEC3_PTR(out_rot), FA_VEC3_PTR(out_rot));
                VEC_Normalize(FA_CVEC3_PTR(out_rot + 3), FA_VEC3_PTR(out_rot + 3));
                if (!needs_cross) {
                    out_rot[6] = out_rot[6] + other_rot[6];
                    out_rot[7] = out_rot[7] + other_rot[7];
                    out_rot[8] = out_rot[8] + other_rot[8];
                    VEC_Normalize(FA_CVEC3_PTR(out_rot + 6), FA_VEC3_PTR(out_rot + 6));
                } else
                    FaG3d_CrossRotRow2(out_rot);
                return;
            }
        }
    } while (0);

    if (FaG3d_DecodePackedRot(out_rot, pivot_tbl, packed_tbl, samples[frame_idx]))
        FaG3d_CrossRotRow2(out_rot);
    else
        VEC_Normalize(FA_CVEC3_PTR(out_rot + 6), FA_VEC3_PTR(out_rot + 6));
}
