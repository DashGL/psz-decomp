// FUN_02082814 - readable. matched: src/arm9/FUN_02082814.c
/* Roll a weighted tier index [0, 3] from the 3x4 area-generation probability table by level. */
#include <psz_gameplay_v2.h>

int AreaGen_RollTierIndex(void *gen_ctx, s32 level_val)
{
    AreaTierProbTable local_table = g_AreaTierProbTable;
    u32 *tier_row, cum_weight, roll_val;
    s32 tier_idx, col_idx;

    if (level_val <= AREA_GEN_LEVEL_TIER1_MAX)
        tier_idx = 0;
    else if (level_val <= AREA_GEN_LEVEL_TIER2_MAX)
        tier_idx = 1;
    else
        tier_idx = 2;
    tier_row = local_table.weights + AREA_GEN_WEIGHT_COLS * tier_idx;
    roll_val = Gp2_AreaGenRandBounded(AREA_GEN_ROLL_MAX);
    cum_weight = 0;
    for (col_idx = 0; col_idx < AREA_GEN_WEIGHT_COLS; col_idx++) {
        cum_weight += tier_row[col_idx];
        if (roll_val < cum_weight)
            return col_idx;
    }
    return 0;
}
