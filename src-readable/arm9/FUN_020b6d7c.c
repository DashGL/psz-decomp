// FUN_020b6d7c - readable. matched: src/arm9/FUN_020b6d7c.c
/* Return 1 if the actor has immunity to the mapped status effect or all-status immunity. */
#include <psz_engine_v2.h>

s32 CharStat_HasStatusImmunity(void *actor, s32 status_idx)
{
    if (CharStat_HasEquipEffect(actor, g_StatusImmunityMap[status_idx]) ||
        CharStat_HasEquipEffect(actor, STATUS_IMMUNITY_ALL))
        return 1;
    return 0;
}
