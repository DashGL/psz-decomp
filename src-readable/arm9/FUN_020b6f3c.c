// FUN_020b6f3c - readable. matched: src/arm9/FUN_020b6f3c.c
/* Return the fixed-point technique power multiplier for indices 19..29, or 1.0 otherwise. */
#include <psz_engine_v5.h>

u32 TechStat_GetPowerMultiplier(void *ctx, s32 tech_index)
{
    if (tech_index >= TECH_INDEX_MIN && tech_index <= TECH_INDEX_MAX) {
        s32 tech_group = (tech_index - TECH_INDEX_MIN) / 2;
        s32 use_secondary = ENG5_IS_BIT_SET(tech_index - TECH_INDEX_MIN, 1);
        s32 tech_level = TechStat_GetLearnedLevel(ctx, tech_group);
        TechTableEntry entry;

        if (tech_level < TECH_LEVEL_MIN || tech_level > TECH_LEVEL_MAX)
            tech_level = TECH_LEVEL_MIN;
        entry = *TechDb_GetEntry(tech_group, tech_level);
        return ENG5_FX_PCT(use_secondary ? entry.secondary_pct : entry.primary_pct);
    }
    return FX32_ONE;
}
