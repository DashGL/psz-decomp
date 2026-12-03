// FUN_020c78b8 - readable. matched: src/arm9/FUN_020c78b8.c
/* Seed the global GameSpy PRNG, clamping 0 to 1 and masking to 31 bits. */
#include "psz_upper_v2.h"

void GsRng_Seed(u32 seed_val)
{
    g_GsRngState.seed = seed_val ? (seed_val & GS_RNG_MOD_MASK) : 1;
}
