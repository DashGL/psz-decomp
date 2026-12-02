// FUN_020b67d8 - readable. matched: src/arm9/FUN_020b67d8.c
/* Return character ATA scaled by mult->ata_scale/10 when provided, plus material ATA. */
#include <psz_engine_v2.h>

s32 CharStat_GetScaledAta(CharStatBlock *stats, const StatMultTable *mult)
{
    if (mult)
        return ENG2_SCALE_DIV10(stats->base_ata, mult->ata_scale) + stats->mat_ata;
    return stats->base_ata + stats->mat_ata;
}
