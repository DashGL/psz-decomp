// FUN_0203ff68 - readable. matched: src/arm9/FUN_0203ff68.c
/* Return the mounted EnemyAssetHeader for enemy_id, or NULL if not loaded. */
#include <psz_enemy.h>

EnemyAssetHeader *EnemyResourceCache_GetHeader(EnemyResourceCache *cache, int enemy_id)
{
    EnemyResourceSlot *slot = EnemyResourceCache_FindSlot(cache, enemy_id);

    if (slot)
        return slot->header;
    return 0;
}
