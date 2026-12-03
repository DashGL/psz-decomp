// FUN_0201f334 - readable. matched: src/arm9/FUN_0201f334.c
/* Sample an NNS_G3d texture SRT scalar track (constant, 16-bit or 32-bit, with 1x/2x/4x decimation). */
#include "psz_arm9_final_a.h"

unsigned int FaG3d_SampleTexSrtTrack(unsigned int res_base, unsigned int track_flags, unsigned int value_or_ofs, unsigned int frame_idx)
{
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
                        frame_idx >>= 1;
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
                        unsigned int major_idx, val_a, val_b;
                        if (frame_idx & 2) {
                            frame_idx >>= 2;
                            major_idx = frame_idx + 1;
                        } else {
                            major_idx = frame_idx >> 2;
                            frame_idx = major_idx + 1;
                        }
                        if (track_flags & 0x10000000u) {
                            val_a = FA_S16_DEREF(res_base + major_idx * 2);
                            val_b = FA_S16_DEREF(res_base + frame_idx * 2);
                        } else {
                            val_a = FA_U32_DEREF(res_base + major_idx * 4);
                            val_b = FA_U32_DEREF(res_base + frame_idx * 4);
                        }
                        val_a = val_a * 3;
                        return FA_INT(val_a + val_b) >> 2;
                    } else {
                        frame_idx >>= 2;
                        break;
                    }
                } else
                    frame_idx >>= 2;
            }
        }
        if (track_flags & 0x10000000u)
            return FA_S16_DEREF(res_base + frame_idx * 2);
        return FA_U32_DEREF(res_base + frame_idx * 4);
    } while (0);

    {
        unsigned int val_a, val_b;
        if (track_flags & 0x10000000u) {
            const short *samples16 = FA_CFX16_PTR(res_base) + frame_idx;
            val_a = FA_S16_DEREF(res_base + frame_idx * 2);
            val_b = samples16[1];
        } else {
            val_a = FA_U32_DEREF(res_base + frame_idx * 4);
            val_b = FA_U32_DEREF(res_base + frame_idx * 4 + 4);
        }
        return FA_INT(val_a + val_b) >> 1;
    }
}
