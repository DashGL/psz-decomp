// FUN_020eb420 - readable. matched: src/arm9/FUN_020eb420.c
/* Static initializer: zero-fill the 3-element 64-bit pair array B. */
#include "psz_upper_v4.h"

void StaticInit_ClearPairSlotsB(void)
{
    StaticPair64 zero_pair = g_StaticZeroPair64;
    g_StaticPairArrayB[0] = zero_pair;
    g_StaticPairArrayB[1] = zero_pair;
    g_StaticPairArrayB[2] = zero_pair;
}
