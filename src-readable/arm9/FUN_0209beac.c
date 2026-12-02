// FUN_0209beac - readable. matched: src/arm9/FUN_0209beac.c
/* Draw a bounded random unsigned value from the override stage RNG if active, or the default global RNG. */
#include <psz_ui_v5.h>

u32 StageRng_NextBounded(u32 upper_bound)
{
    void *rng = g_StageRngOverride;

    if (rng)
        return StageRng_Roll(rng, upper_bound);
    return StageRng_Roll(g_StageRngFallback, upper_bound);
}
