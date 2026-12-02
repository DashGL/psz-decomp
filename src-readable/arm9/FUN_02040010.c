// FUN_02040010 - readable. matched: src/arm9/FUN_02040010.c
/* Return 1 if enemy_id currently has a mounted EnemyAssetHeader in the cache. */
#include <psz_enemy.h>

int EnemyResourceCache_IsLoaded(EnemyResourceCache *cache, int enemy_id)
{
    EnemyResourceSlot *slot = EnemyResourceCache_FindSlot(cache, enemy_id);

    if (slot) {
        if (slot->header)
            return 1;
        return 0;
    }
    return 0;
}
