// FUN_020b5f50 - readable. matched: src/arm9/FUN_020b5f50.c
/* Return unscaled character base ATA plus material bonus. */
#include <psz_engine_v2.h>

s32 CharStat_GetBaseAta(CharStatBlock *stats)
{
    return CharStat_GetScaledAta(stats, 0);
}
