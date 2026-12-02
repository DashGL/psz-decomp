// FUN_020b6da4 - readable. matched: src/arm9/FUN_020b6da4.c
/* Return whether the actor has all-status immunity equipped. */
#include <psz_engine_v2.h>

s32 CharStat_HasAllStatusImmunity(void *actor)
{
    return CharStat_HasEquipEffect(actor, STATUS_IMMUNITY_ALL);
}
