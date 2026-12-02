// FUN_020781c8 - readable. matched: src/arm9/FUN_020781c8.c
/* Return 1 if entity_id is within the valid entity ID table bounds (0..644). */
#include <psz_quest_data.h>

int EntityId_IsInBounds(int entity_id)
{
    if (entity_id >= 0 && entity_id < ENTITY_ID_COUNT)
        return 1;
    return 0;
}
