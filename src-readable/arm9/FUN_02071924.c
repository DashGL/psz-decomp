// FUN_02071924 - readable. matched: src/arm9/FUN_02071924.c
/* Update the field node pool's area ID from the quest cache and refresh all 20 node slots. */
#include <psz_gameplay_v3.h>

void FieldNodePool_RefreshArea(FieldNodePool *pool)
{
    s32 slot_idx;
    pool->area_id = Gp3_QuestCacheGetAreaId(Gp3_QuestCacheGetInstance());
    for (slot_idx = 0; slot_idx < FIELD_NODE_POOL_COUNT; slot_idx++)
        Gp3_FieldNodeRefresh(&pool->slots[slot_idx]);
}
