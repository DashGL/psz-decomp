// FUN_020b60d8 - readable. matched: src/arm9/FUN_020b60d8.c
/* Return character ATP scaled by mult->atp_scale/10 when provided, plus material ATP. */
#include <psz_engine_v2.h>

s32 CharStat_GetScaledAtp(CharStatBlock *stats, const StatMultTable *mult)
{
    if (mult)
        return ENG2_SCALE_DIV10(stats->base_atp, mult->atp_scale) + stats->mat_atp;
    return stats->base_atp + stats->mat_atp;
}
