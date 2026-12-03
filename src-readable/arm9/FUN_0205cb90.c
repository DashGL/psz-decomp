// FUN_0205cb90 - readable. matched: src/arm9/FUN_0205cb90.c
/* Binary-search the fixed-point sine table to compute the 16-bit angle index of arcsin(x). */
#include "psz_nitro_arm_v5.h"

u16 FX_AsinIdx(s32 x)
{
    s32 low;
    s32 high;
    s32 center;
    if (x >= 0) {
        low = FX_ASIN_POS_LO;
        high = FX_ASIN_POS_HI;
    } else {
        low = FX_ASIN_NEG_LO;
        high = FX_ASIN_NEG_HI;
    }
    s16 key_sin = N5_S16(x);
    if (low <= high) {
        do {
            center = (low + high) / 2;
            s16 table_sin = g_FxSinCosTable[center].sin_val;
            if (key_sin == table_sin)
                break;
            if (table_sin < key_sin)
                low = center + 1;
            else
                high = center - 1;
        } while (low <= high);
    }
    return N5_U16((center << 17) / 8192);
}
