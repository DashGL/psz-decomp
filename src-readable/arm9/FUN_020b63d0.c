// FUN_020b63d0 - readable. matched: src/arm9/FUN_020b63d0.c
/* Return raw character DFP (alternate entry summing base_dfp and mat_dfp). */
#include <psz_engine_v2.h>

u32 CharStat_GetRawDfpAlt(CharStatBlock *stats)
{
    return stats->base_dfp + stats->mat_dfp;
}
