// FUN_0203fde0 - readable. matched: src/arm9/FUN_0203fde0.c
/* Release all EnemyResourceSlots, clear the pending load queue, and reset loading_slot. */
#include <psz_enemy.h>

void EnemyResourceCache_UnloadAll(EnemyResourceCache *cache)
{
    int i;
    int count = cache->slot_count;

    for (i = 0; i < count; i++) {
        EnemyResourceSlot_Release(cache, &cache->slots[i]);
        cache->pending_ids[i] = -1;
    }
    cache->loading_slot = -1;
}
