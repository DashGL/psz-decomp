// FUN_02023f2c - readable. matched: src/arm9/FUN_02023f2c.c
/* Advance the CPS 64-bit linear congruential PRNG and return its upper 32 bits. */
#include "psz_nns_arm_v3.h"

u32 CPSi_NextRandomU32(void)
{
    g_CpsStateDat.rng_state = g_CpsStateDat.rng_mul * g_CpsStateDat.rng_state + g_CpsStateDat.rng_add;
    return NNS3_U32(g_CpsStateDat.rng_state >> 32);
}
