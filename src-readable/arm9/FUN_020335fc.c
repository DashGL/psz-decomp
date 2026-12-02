// FUN_020335fc - readable. matched: src/arm9/FUN_020335fc.c
/* Validate an entity ID and query state A from its entity table slot. */
#include <psz_stage_v2.h>

s32 EntityTable_QueryStateA(s32 entity_id)
{
    if (EntityId_IsValid(entity_id))
        return EntitySlot_QueryStateA(EntityTable_GetSlot(g_EntityTable, entity_id));
    return 0;
}
