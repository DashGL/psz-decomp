// FUN_0209e390 - readable. matched: src/arm9/FUN_0209e390.c
/* Subtract the base threshold for tier_idx [0..2] from raw_val, returning 0 if out of range. */
#include <psz_world_fx.h>

s32 FieldHud_SubtractTierBase(u32 raw_val, s32 tier_idx)
{
    if (tier_idx >= 0 && tier_idx < FIELD_HUD_TIER_COUNT)
        return raw_val - g_FieldHudTierBaseTable[tier_idx];
    return 0;
}
