// FUN_0201f434 - readable. matched: src/arm9/FUN_0201f434.c
/* Sample a packed (cos, sin) fx16 pair from an NNS_G3d texture rotation animation track. */
#include "psz_arm9_final_a.h"

unsigned int FaG3d_SampleTexRotTrack(unsigned int res_base, unsigned int track_flags, unsigned int value_or_ofs, unsigned int frame_idx)
{
    unsigned int pair_idx;
    if (track_flags & 0x20000000u)
        return value_or_ofs;
    res_base += value_or_ofs;

    do {
        if (track_flags & 0xc0000000u) {
            unsigned int limit = track_flags & 0xffff;
            if (track_flags & 0x40000000u) {
                if (frame_idx & 1) {
                    if (frame_idx > limit)
                        frame_idx = (limit >> 1) + 1;
                    else {
                        pair_idx = frame_idx >> 1;
                        break;
                    }
                } else
                    frame_idx >>= 1;
            } else {
                unsigned int phase = frame_idx & 3;
                if (phase) {
                    if (frame_idx > limit)
                        frame_idx = (limit >> 2) + phase;
                    else if (frame_idx & 1) {
                        if (frame_idx & 2) {
                            frame_idx >>= 2;
                            pair_idx = frame_idx + 1;
                        } else {
                            pair_idx = frame_idx >> 2;
                            frame_idx = pair_idx + 1;
                        }
                        {
                            int sin_a = FA_S16_DEREF(res_base + pair_idx * 4 + 2);
                            int cos_a = FA_S16_DEREF(res_base + pair_idx * 4);
                            int sin_b = FA_S16_DEREF(res_base + frame_idx * 4 + 2);
                            int cos_b = FA_S16_DEREF(res_base + frame_idx * 4);
                            int sin_mix = (sin_a + sin_a + sin_a + sin_b) >> 2;
                            int cos_mix = (cos_a + cos_a + cos_a + cos_b) >> 2;
                            return FA_USHORT(cos_mix) | (FA_UINT(sin_mix) << 16);
                        }
                    } else {
                        pair_idx = frame_idx >> 2;
                        break;
                    }
                } else
                    frame_idx >>= 2;
            }
        }
        return FA_U32_DEREF(res_base + frame_idx * 4);
    } while (0);

    return FA_USHORT((FA_S16_DEREF(res_base + pair_idx * 4) + FA_S16_DEREF(res_base + pair_idx * 4 + 4)) >> 1)
           | (FA_UINT((FA_S16_DEREF(res_base + pair_idx * 4 + 2) + FA_S16_DEREF(res_base + pair_idx * 4 + 6)) >> 1) << 16);
}
