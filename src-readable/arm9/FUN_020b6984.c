// FUN_020b6984 - readable. matched: src/arm9/FUN_020b6984.c
/* Return raw character EVP (alternate entry summing base_evp and mat_evp). */
#include <psz_engine_v2.h>

u32 CharStat_GetRawEvpAlt(CharStatBlock *stats)
{
    return stats->base_evp + stats->mat_evp;
}
