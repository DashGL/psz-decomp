// FUN_020b6028 - readable. matched: src/arm9/FUN_020b6028.c
/* Return raw character EVP (base_evp plus material EVP). */
#include <psz_engine_v2.h>

u32 CharStat_GetRawEvp(CharStatBlock *stats)
{
    return stats->base_evp + stats->mat_evp;
}
