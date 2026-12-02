// FUN_02033620 - readable. matched: src/arm9/FUN_02033620.c
/* Validate an entity ID and query state B from its entity table slot. */
#include <psz_stage_v2.h>

s32 EntityTable_QueryStateB(s32 entity_id)
{
    if (EntityId_IsValid(entity_id))
        return EntitySlot_QueryStateB(EntityTable_GetSlot(g_EntityTable, entity_id));
    return 0;
}
