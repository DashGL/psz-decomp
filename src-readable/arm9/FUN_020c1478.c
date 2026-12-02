// FUN_020c1478 - readable. matched: src/arm9/FUN_020c1478.c
/* Initialize a 64-bit LCG PRNG instance with seed and standard constants, returning it. */
#include <psz_engine.h>

Prng64State *Prng64_Init(Prng64State *rng, u64 seed)
{
    rng->state = seed;
    rng->multiplier = PRNG64_LCG_MULT;
    rng->increment = PRNG64_LCG_INC;
    return rng;
}
