// FUN_02078198 - readable. matched: src/arm9/FUN_02078198.c
/* Return 1 if entity_id falls within the object entity ID range (4..515). */
#include <psz_quest_data.h>

int EntityId_IsObject(int entity_id)
{
    if (entity_id >= ENTITY_OBJECT_ID_FIRST && entity_id <= ENTITY_OBJECT_ID_LAST)
        return 1;
    return 0;
}
