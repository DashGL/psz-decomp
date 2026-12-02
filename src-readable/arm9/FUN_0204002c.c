// FUN_0204002c - readable. matched: src/arm9/FUN_0204002c.c
/* Return 1 if enemy_id is already loaded or queued in pending_ids[0..2]. */
#include <psz_enemy.h>

int EnemyResourceCache_IsLoadedOrQueued(EnemyResourceCache *cache, int enemy_id)
{
    int i;

    if (EnemyResourceCache_IsLoaded(cache, enemy_id))
        return 1;
    for (i = 0; i < ENEMY_CACHE_SLOT_COUNT; i++) {
        if (cache->pending_ids[i] == enemy_id)
            return 1;
    }
    return 0;
}
