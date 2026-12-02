// FUN_020938d0 - readable. matched: src/arm9/FUN_020938d0.c
/* Advance a 64-bit LCG RNG state and return a 32-bit value scaled to [0, upper_bound). */
#include <psz_msg_ui.h>

u32 UiLcgRng_NextBounded(UiLcgRng *rng, u32 upper_bound)
{
    u64 scaled;

    rng->state = rng->mult * rng->state + rng->addend;
    if (upper_bound == 0)
        scaled = rng->state;
    else
        scaled = UiLcgRng_MulHigh(rng->state, upper_bound);
    return UiLcgRng_High32(scaled);
}
