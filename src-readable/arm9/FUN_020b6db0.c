// FUN_020b6db0 - readable. matched: src/arm9/FUN_020b6db0.c
/* Return 1 if the actor has freeze immunity or all-status immunity equipped. */
#include <psz_engine_v2.h>

s32 CharStat_HasFreezeOrAllImmunity(void *actor)
{
    if (CharStat_HasEquipEffect(actor, STATUS_IMMUNITY_FREEZE) ||
        CharStat_HasEquipEffect(actor, STATUS_IMMUNITY_ALL))
        return 1;
    return 0;
}
