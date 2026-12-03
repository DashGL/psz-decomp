// FUN_02003aac - readable. matched: src/arm9/FUN_02003aac.c
/* Seed the global MSL linear congruential pseudo-random number generator (srand). */
#include <psz_sdk_arm_v3.h>

void MSL_SRand(s32 seed)
{
    g_MslRandSeed[0] = SDK_V3_U32(seed);
}
