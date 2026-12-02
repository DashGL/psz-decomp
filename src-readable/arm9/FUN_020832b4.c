// FUN_020832b4 - readable. matched: src/arm9/FUN_020832b4.c
/* Draw a bounded pseudo-random integer in [0, bound) from the active map RNG state. */
#include <psz_save.h>

u32 AreaGen_RandBounded(u32 bound)
{
    void *rng_ctx = MapRng_GetState();

    return MapRng_NextBounded(rng_ctx, bound);
}
