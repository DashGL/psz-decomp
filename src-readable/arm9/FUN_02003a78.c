// FUN_02003a78 - readable. matched: src/arm9/FUN_02003a78.c
/* Advance the global MSL linear congruential PRNG and return a 15-bit value (rand). */
#include <psz_sdk_arm_v3.h>

u32 MSL_Rand(void)
{
    u32 *seed_ptr = g_MslRandSeed;
    u32 next_state = *seed_ptr * MSL_LCG_MULT + MSL_LCG_INC;

    *seed_ptr = next_state;
    return (next_state >> 16) & MSL_RAND_MASK;
}
