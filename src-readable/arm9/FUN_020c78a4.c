// FUN_020c78a4 - readable. matched: src/arm9/FUN_020c78a4.c
/* Step and store the global GameSpy PRNG seed, returning the new pseudo-random value. */
#include "psz_upper_v2.h"

u32 GsRng_Next(void)
{
    u32 next_val = GsRng_Step(g_GsRngState.seed);
    g_GsRngState.seed = next_val;
    return next_val;
}
