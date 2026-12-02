// FUN_020b6568 - readable. matched: src/arm9/FUN_020b6568.c
/* Return character MST scaled by mult->mst_scale/10 when provided, plus material MST. */
#include <psz_engine_v2.h>

s32 CharStat_GetScaledMst(CharStatBlock *stats, const StatMultTable *mult)
{
    if (mult)
        return ENG2_SCALE_DIV10(stats->base_mst, mult->mst_scale) + stats->mat_mst;
    return stats->base_mst + stats->mat_mst;
}
