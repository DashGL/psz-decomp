// FUN_0209ad1c - readable. matched: src/arm9/FUN_0209ad1c.c
/* Advance the global 64-bit world LCG and return a value scaled by upper_bound. */
#include <psz_world_fx.h>

u32 WorldRng_NextBounded(u32 upper_bound)
{
    u64 rng_state = g_WorldRngState[1] * g_WorldRngState[0] + g_WorldRngState[2];

    g_WorldRngState[0] = rng_state;
    if (upper_bound)
        rng_state = (rng_state >> 32) * upper_bound;
    return WORLDFX_HI32(rng_state);
}
