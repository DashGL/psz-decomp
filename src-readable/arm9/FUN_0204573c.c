// FUN_0204573c - readable. matched: src/arm9/FUN_0204573c.c
// Looks up the 4 Mag feeding stat modifiers for mag_type (0..21) and item column.

#include <psz_effect.h>

extern MagFeedIndexRow g_MagFeedIndexTable[];
extern s8 g_MagFeedStatTable[][10];

int MagParamDB_GetFeedStats(s8 *out_stats, int mag_type, int item_col) {
    int result = 0;
    if (mag_type < MAG_TYPE_COUNT) {
        out_stats[0] = g_MagFeedStatTable[g_MagFeedIndexTable[mag_type].stats[0]][item_col];
        out_stats[1] = g_MagFeedStatTable[g_MagFeedIndexTable[mag_type].stats[1]][item_col];
        out_stats[2] = g_MagFeedStatTable[g_MagFeedIndexTable[mag_type].stats[2]][item_col];
        out_stats[3] = g_MagFeedStatTable[g_MagFeedIndexTable[mag_type].stats[3]][item_col];
        result = 1;
    }
    return result;
}
