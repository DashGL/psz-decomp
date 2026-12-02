// FUN_0206e8e8 - readable. matched: src/arm9/FUN_0206e8e8.c
/* Populate a LevelStatsOut record from level 1 and zero its dynamic slot arrays. */
#include <psz_field_ai.h>

extern LevelDataMgr *g_LevelDataMgr;

int LevelDataMgr_InitLevel1Stats(void *table_ctx, LevelStatsOut *stats_out)
{
    if (g_LevelDataMgr) {
        int loaded = LevelDataMgr_GetLevelStats(table_ctx, LEVEL_STATS_DEFAULT_LEVEL, stats_out);
        int idx;

        stats_out->header_a = 0;
        stats_out->header_b = 0;
        stats_out->initialized = 1;
        for (idx = 0; idx < LEVEL_STATS_TECH_COUNT; ++idx)
            stats_out->tech_slots[idx] = 0;
        for (idx = 0; idx < LEVEL_STATS_RESIST_COUNT; ++idx)
            stats_out->resist_slots[idx] = 0;
        return loaded;
    }
    return 0;
}
