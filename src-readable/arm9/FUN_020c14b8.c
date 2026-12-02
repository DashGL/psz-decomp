// FUN_020c14b8 - readable. matched: src/arm9/FUN_020c14b8.c
/* Reset a 64-bit LCG PRNG instance with a new seed and standard constants, returning it. */
#include <psz_engine.h>

Prng64State *Prng64_Reset(Prng64State *rng, u64 seed)
{
    rng->state = seed;
    rng->multiplier = PRNG64_LCG_MULT;
    rng->increment = PRNG64_LCG_INC;
    return rng;
}
