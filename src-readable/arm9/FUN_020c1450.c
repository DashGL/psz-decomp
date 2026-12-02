// FUN_020c1450 - readable. matched: src/arm9/FUN_020c1450.c
/* Seed the global 64-bit LCG PRNG state with standard Knuth/MMIX constants. */
#include <psz_engine.h>

void Prng64_SeedGlobal(u64 seed)
{
    g_Prng64State.state = seed;
    g_Prng64State.multiplier = PRNG64_LCG_MULT;
    g_Prng64State.increment = PRNG64_LCG_INC;
}
