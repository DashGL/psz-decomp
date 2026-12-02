// FUN_0203ffe8 - readable. matched: src/arm9/FUN_0203ffe8.c
/* Return pointer to the index-th 20-byte EnemySubResource for enemy_id, or NULL. */
#include <psz_enemy.h>

EnemySubResource *EnemyResourceCache_GetSubResource(EnemyResourceCache *cache, int enemy_id, u32 index)
{
    EnemyResourceSlot *slot = EnemyResourceCache_FindSlot(cache, enemy_id);

    if (slot)
        return &slot->sub_resources[index];
    return 0;
}
