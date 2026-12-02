// FUN_020b5e48 - readable. matched: src/arm9/FUN_020b5e48.c
/* Return unscaled character base MST plus material bonus. */
#include <psz_engine_v2.h>

s32 CharStat_GetBaseMst(CharStatBlock *stats)
{
    return CharStat_GetScaledMst(stats, 0);
}
