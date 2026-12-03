// FUN_020eb690 - readable. matched: src/arm9/FUN_020eb690.c
/* Static initializer: zero-fill the 3-element 64-bit pair array C. */
#include "psz_upper_v4.h"

void StaticInit_ClearPairSlotsC(void)
{
    u32 zero_lo = UPPER4_PAIR64_WORDS(g_StaticZeroPair64)[0];
    u32 zero_hi = UPPER4_PAIR64_WORDS(g_StaticZeroPair64)[1];
    u32 *dst = UPPER4_PAIR64_WORDS(g_StaticPairArrayC[0]);
    dst[0] = zero_lo;
    dst[1] = zero_hi;
    dst[2] = zero_lo;
    dst[3] = zero_hi;
    dst[4] = zero_lo;
    dst[5] = zero_hi;
}
