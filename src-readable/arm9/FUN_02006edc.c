// FUN_02006edc - readable. matched: src/arm9/FUN_02006edc.c
/* Round an MSL decimal value to count significant digits using round-to-even. */
#include <psz_sdk_arm_v3.h>

void MSL_DecRoundToLength(MslDecimal *dec, s32 count)
{
    s32 round_dir;

    if (count <= 0 || count >= dec->length)
        return;
    round_dir = MSL_DecCompareHalf(dec, count);
    dec->length = SDK_V3_U8(count);
    if (round_dir >= 0)
        MSL_DecIncrementDigit(dec, count);
}
