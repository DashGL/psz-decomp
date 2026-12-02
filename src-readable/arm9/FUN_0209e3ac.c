// FUN_0209e3ac - readable. matched: src/arm9/FUN_0209e3ac.c
/* Halve the tier-adjusted value and clamp tier 1 results of 1 up to 2. */
#include <psz_world_fx.h>

s32 FieldHud_GetAdjustedTierHalf(u32 raw_val, s32 tier_idx)
{
    s32 scaled_half = FieldHud_SubtractTierBase(raw_val, tier_idx) / 2;

    if (tier_idx == 1 && scaled_half == 1)
        return 2;
    return scaled_half;
}
