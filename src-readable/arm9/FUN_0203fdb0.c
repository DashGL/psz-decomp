// FUN_0203fdb0 - readable. matched: src/arm9/FUN_0203fdb0.c
/* Unload enemy_id from the cache and remove any pending async load entry for it. */
#include <psz_enemy.h>

void EnemyResourceCache_UnloadEnemy(EnemyResourceCache *cache, int enemy_id)
{
    EnemyResourceSlot *slot = EnemyResourceCache_FindSlot(cache, enemy_id);
    int count;
    int i;

    if (slot)
        EnemyResourceSlot_Release(cache, slot);
    for (i = 0, count = cache->slot_count; i < count; i++) {
        s32 *pending = cache->pending_ids;
        if (pending[i] == enemy_id)
            pending[i] = -1;
    }
}
