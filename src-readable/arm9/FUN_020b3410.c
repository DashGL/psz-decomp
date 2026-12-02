// FUN_020b3410 - readable. matched: src/arm9/FUN_020b3410.c
/* Advance the 64-bit LCG state and return a 32-bit uniform value in [0, bound) or high 32 bits. */
#include <psz_shop_ui.h>

u32 ShopLcgRng_NextBounded(ShopLcgRng *rng, u32 bound)
{
    u64 scaled;

    rng->state = rng->multiplier * rng->state + rng->increment;
    if (bound == 0)
        scaled = rng->state;
    else
        scaled = ShopLcgRng_MulHigh(rng->state, bound);
    return ShopLcgRng_High32(scaled);
}
