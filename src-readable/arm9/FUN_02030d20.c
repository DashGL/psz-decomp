// FUN_02030d20 - readable. matched: src/arm9/FUN_02030d20.c
/* Advance a 64-bit linear congruential PRNG and scale its upper 32 bits into [0, max_val). */
#include <psz_stage_col.h>

u32 StageRng_Step(StageRngState *rng, u32 max_val)
{
    u64 scaled;

    rng->seed = rng->multiplier * rng->seed + rng->increment;
    if (max_val == 0)
        scaled = rng->seed;
    else
        scaled = (rng->seed >> 32) * STAGE_U64(max_val);
    return STAGE_RNG_HI32(scaled);
}
