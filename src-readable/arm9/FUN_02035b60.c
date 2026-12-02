// FUN_02035b60 - readable. matched: src/arm9/FUN_02035b60.c
/* Advance the global stage 64-bit LCG PRNG and scale its upper 32 bits into [0, upper_bound). */
#include <psz_stage_col.h>

u32 StageRng_RandRange(u32 upper_bound)
{
    u64 next_seed = g_StageRngGlobal[1] * g_StageRngGlobal[0] + g_StageRngGlobal[2];
    g_StageRngGlobal[0] = next_seed;
    if (upper_bound)
        next_seed = (next_seed >> 32) * upper_bound;
    return STAGE_RNG_HI32(next_seed);
}
