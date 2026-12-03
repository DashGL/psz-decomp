// FUN_0201e024 - readable. matched: src/arm9/FUN_0201e024.c
/* Sample an integer-frame NNS_G3d joint translation track with optional 2x or 4x keyframe decimation. */
#define FA_SELF_0201E024
#include "psz_arm9_final_a.h"

void FaG3d_GetTransData(s32 *out_val, s32 frame, const u32 *track, const u8 *res_anm)
{
    u32 frame_idx = FA_U32(frame >> 12);
    const u8 *samples = res_anm + track[1];
    u32 flags = track[0];
    u32 sample_idx, sub_idx, last_interp;

    do {
        if (!(flags & 0xc0000000u)) {
            sample_idx = frame_idx;
            break;
        }
        last_interp = (flags & 0x1fff0000u) >> 16;
        if (flags & 0x40000000u) {
            if (frame_idx & 1) {
                if (frame_idx > last_interp) {
                    sample_idx = (last_interp >> 1) + 1;
                    break;
                }
                sample_idx = frame_idx >> 1;
            } else {
                sample_idx = frame_idx >> 1;
                break;
            }
        } else {
            if (frame_idx & 3) {
                if (frame_idx > last_interp) {
                    sample_idx = (last_interp >> 2) + (frame_idx & 3);
                    break;
                }
                if (frame_idx & 1) {
                    if (frame_idx & 2) {
                        sample_idx = frame_idx >> 2;
                        sub_idx = sample_idx + 1;
                    } else {
                        sub_idx = frame_idx >> 2;
                        sample_idx = sub_idx + 1;
                    }
                    if (flags & 0x20000000u) {
                        s32 weighted = FA_CFX16_PTR(samples)[sub_idx] * 3;
                        *out_val = (weighted + FA_CFX16_PTR(samples)[sample_idx]) >> 2;
                    } else {
                        s64 weighted = FA_S64(FA_CFX32_PTR(samples)[sub_idx]) * 3;
                        *out_val = FA_S32((weighted + FA_CFX32_PTR(samples)[sample_idx]) >> 2);
                    }
                    return;
                }
                sample_idx = frame_idx >> 2;
            } else {
                sample_idx = frame_idx >> 2;
                break;
            }
        }
        if (flags & 0x20000000u)
            *out_val = (FA_CFX16_PTR(samples)[sample_idx] + *(FA_CFX16_PTR(samples) + sample_idx + 1)) >> 1;
        else
            *out_val = (FA_CFX32_PTR(samples)[sample_idx] >> 1) + (*(FA_CFX32_PTR(samples) + sample_idx + 1) >> 1);
        return;
    } while (0);

    if (flags & 0x20000000u)
        *out_val = FA_CFX16_PTR(samples)[sample_idx];
    else
        *out_val = FA_CFX32_PTR(samples)[sample_idx];
}
