// FUN_020781b0 - readable. matched: src/arm9/FUN_020781b0.c
/* Return 1 if entity_id falls within the entity class ID range (0x204..0x283). */
#include <psz_quest_data.h>

int EntityId_IsClassRange(int entity_id)
{
    if (entity_id >= ENTITY_CLASS_ID_FIRST && entity_id <= ENTITY_CLASS_ID_LAST)
        return 1;
    return 0;
}
