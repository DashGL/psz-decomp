// FUN_02043a40 - readable. matched: src/arm9/FUN_02043a40.c
/* Look up the stage rank limit value for a 1-based rank, clamped to [0, 4]. */
#include <psz_stage_ext.h>

u32 StageRank_GetLimitValue(u32 rank_num)
{
    s32 table_idx = STAGE_EXT_RANK_IDX(rank_num);
    if (table_idx < 0)
        table_idx = 0;
    else if (table_idx >= STAGE_RANK_TABLE_COUNT)
        table_idx = STAGE_RANK_TABLE_LAST;
    return g_StageRankLimitTable[table_idx];
}
