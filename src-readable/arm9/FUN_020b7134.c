// FUN_020b7134 - readable. matched: src/arm9/FUN_020b7134.c
/* Return raw character max PP (base_pp plus material PP). */
#include <psz_engine_v2.h>

u32 CharStat_GetMaxPpRaw(CharStatBlock *stats)
{
    return stats->base_pp + stats->mat_pp;
}
