// FUN_02006e20 - readable. matched: src/arm9/FUN_02006e20.c
/* Compare a decimal's fractional tail at pos against half-way using round-to-even ties. */
#include <psz_sdk_arm_v3.h>

s32 MSL_DecCompareHalf(MslDecimal *dec, s32 pos)
{
    u8 first_dropped = dec->digits[pos];
    u8 *cursor = &dec->digits[pos];
    u8 *end;

    if (first_dropped > 5)
        return 1;
    if (first_dropped < 5)
        return -1;
    end = &dec->digits[dec->length];
    for (cursor++; cursor < end; cursor++) {
        if (*cursor)
            return 1;
    }
    return (dec->digits[pos - 1] & 1) ? 1 : -1;
}
