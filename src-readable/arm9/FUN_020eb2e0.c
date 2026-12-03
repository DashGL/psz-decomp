// FUN_020eb2e0 - readable. matched: src/arm9/FUN_020eb2e0.c
/* Static initializer: zero-fill selected 64-bit pair slots in table A. */
#include "psz_upper_v4.h"

void StaticInit_ClearPairSlotsA(void)
{
    StaticPair64 zero_pair = g_StaticZeroPair64;
    g_StaticPairArrayA[0] = zero_pair;
    g_StaticPairArrayA[9] = zero_pair;
    g_StaticPairArrayA[10] = zero_pair;
    g_StaticPairArrayA[11] = zero_pair;
    g_StaticPairArrayA[12] = zero_pair;
    g_StaticPairArrayA[14] = zero_pair;
}
