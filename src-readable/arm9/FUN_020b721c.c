// FUN_020b721c - readable. matched: src/arm9/FUN_020b721c.c
/* Return raw character max HP from the stat block. */
#include <psz_engine_v2.h>

u32 CharStat_GetRawMaxHp(CharStatBlock *stats)
{
    return stats->max_hp;
}
