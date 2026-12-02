// FUN_0203ff48 - readable. matched: src/arm9/FUN_0203ff48.c
/* Return the first inactive EnemyResourceSlot, or NULL if all 3 slots are occupied. */
#include <psz_enemy.h>

EnemyResourceSlot *EnemyResourceCache_FindFreeSlot(EnemyResourceCache *cache)
{
    EnemyResourceSlot *slot = cache->slots;
    int i;

    for (i = 0; i < cache->slot_count; i++, slot++) {
        if (!slot->active)
            return slot;
    }
    return 0;
}
