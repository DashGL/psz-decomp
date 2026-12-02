// FUN_020b5d44 - readable. matched: src/arm9/FUN_020b5d44.c
/* Return raw character DFP (base_dfp plus material DFP). */
#include <psz_engine_v2.h>

u32 CharStat_GetRawDfp(CharStatBlock *stats)
{
    return stats->base_dfp + stats->mat_dfp;
}
