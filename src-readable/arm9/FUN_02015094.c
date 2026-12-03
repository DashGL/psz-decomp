// FUN_02015094 - readable. matched: src/arm9/FUN_02015094.c
/* Find the first 6-byte BG screen-size table entry fitting (width, height), defaulting to the last entry. */
#include "psz_arm_tail_v1.h"

u8 *NNSi_G2dBGFindSizeEntry(u8 *table, int width, int height)
{
    int idx = 0;
    u8 *cursor = table;

    do {
        if (width <= AT1_G2D_BG_SIZE_W(cursor) && height <= AT1_G2D_BG_SIZE_H(cursor))
            return table + idx * 6;
        idx++;
        cursor += 6;
    } while (idx < 4);
    return table + 18;
}
