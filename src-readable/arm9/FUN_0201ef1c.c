// FUN_0201ef1c - readable. matched: src/arm9/FUN_0201ef1c.c
/* Sample a 15-bit RGB555 material color animation track with constant, 1x, 2x, or 4x decimation. */
#include "psz_arm9_final_a.h"

unsigned short FaG3d_SampleMatColorTrack(unsigned int res_base, unsigned int track_flags, unsigned int frame_idx)
{
    unsigned short *colors;
    unsigned int limit, pair_idx, first_idx, second_idx, col_a, col_b, green, red_blue;

    if (track_flags & 0x20000000u)
        return FA_USHORT(track_flags & 0xffff);
    colors = FA_U16_PTR(res_base + (track_flags & 0xffff));
    if (!(track_flags & 0xc0000000u))
        return colors[frame_idx];
    limit = (track_flags & 0x1fff0000u) >> 16;
    if (track_flags & 0x40000000u) {
        if (frame_idx & 1) {
            if (frame_idx > limit)
                return (colors + (limit >> 1))[1];
            pair_idx = frame_idx >> 1;
        } else
            return colors[frame_idx >> 1];
    } else {
        unsigned int phase = frame_idx & 3;
        if (phase) {
            if (frame_idx > limit)
                return (colors + (limit >> 2))[phase];
            if (frame_idx & 1) {
                if (frame_idx & 2) {
                    second_idx = frame_idx >> 2;
                    first_idx = second_idx + 1;
                } else {
                    first_idx = frame_idx >> 2;
                    second_idx = first_idx + 1;
                }
                col_a = colors[first_idx];
                col_b = colors[second_idx];
                {
                    unsigned int g3 = (col_a & 0x3e0) * 3;
                    unsigned int rb3 = (col_a & 0x7c1f) * 3;
                    green = (g3 + (col_b & 0x3e0)) >> 2;
                    red_blue = (rb3 + (col_b & 0x7c1f)) >> 2;
                    return FA_USHORT((red_blue & 0x7c1f) | (green & 0x3e0));
                }
            }
            pair_idx = frame_idx >> 2;
        } else
            return colors[frame_idx >> 2];
    }

    col_a = colors[pair_idx];
    col_b = (colors + pair_idx)[1];
    green = ((col_a & 0x3e0) + (col_b & 0x3e0)) >> 1;
    red_blue = ((col_a & 0x7c1f) + (col_b & 0x7c1f)) >> 1;
    return FA_USHORT((red_blue & 0x7c1f) | (green & 0x3e0));
}
