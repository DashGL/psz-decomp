// FUN_020b5c58 - readable. matched: src/arm9/FUN_020b5c58.c
/* Return unscaled character base ATP plus material bonus. */
#include <psz_engine_v2.h>

s32 CharStat_GetBaseAtp(CharStatBlock *stats)
{
    return CharStat_GetScaledAtp(stats, 0);
}
