// FUN_020a2f34 - readable. matched: src/arm9/FUN_020a2f34.c
/* Advance a 64-bit LCG RNG and return a 32-bit value, optionally scaled to [0, bound). */
#include <psz_hud_sys.h>

u32 StageLcgRng_Next(StageLcgRng *rng, u32 bound)
{
    u64 scaled;

    rng->state = rng->mult * rng->state + rng->addend;
    if (bound == 0)
        scaled = rng->state;
    else
        scaled = StageLcg_MulHigh(rng->state, bound);
    return StageLcg_High32(scaled);
}
