// FUN_0209bed0 - readable. matched: src/arm9/FUN_0209bed0.c
/* Advance a LootDrop 64-bit LCG instance and return an optionally bounded u32. */
#include <psz_world_fx.h>

u32 LootRng_NextBounded(WorldLcgState *rng, u32 upper_bound)
{
    u64 scaled_val;

    rng->state = rng->mult * rng->state + rng->inc;
    if (upper_bound == 0)
        scaled_val = rng->state;
    else
        scaled_val = WORLDFX_MUL_HI32_U64(rng->state, upper_bound);
    return WORLDFX_HI32(scaled_val);
}
