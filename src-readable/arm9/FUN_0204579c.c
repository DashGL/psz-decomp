// FUN_0204579c - readable. matched: src/arm9/FUN_0204579c.c
// Copies the 5-byte Mag growth row for (group_idx < 12, item_idx < 6) into out_growth.

#include <psz_effect.h>

extern s8 g_MagGrowthTable[MAG_GROWTH_GROUP_COUNT][MAG_GROWTH_ITEM_COUNT][5];

int MagParamDB_GetGrowthRow(s8 *out_growth, int group_idx, int item_idx) {
    int result = 0;
    if (group_idx < MAG_GROWTH_GROUP_COUNT && item_idx < MAG_GROWTH_ITEM_COUNT) {
        out_growth[0] = g_MagGrowthTable[group_idx][item_idx][0];
        out_growth[1] = g_MagGrowthTable[group_idx][item_idx][1];
        out_growth[2] = g_MagGrowthTable[group_idx][item_idx][2];
        out_growth[3] = g_MagGrowthTable[group_idx][item_idx][3];
        out_growth[4] = g_MagGrowthTable[group_idx][item_idx][4];
        result = 1;
    }
    return result;
}
