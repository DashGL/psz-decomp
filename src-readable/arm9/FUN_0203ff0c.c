// FUN_0203ff0c - readable. matched: src/arm9/FUN_0203ff0c.c
/* Find the active EnemyResourceSlot whose mounted header matches enemy_id. */
#include <psz_enemy.h>

EnemyResourceSlot *EnemyResourceCache_FindSlot(EnemyResourceCache *cache, int enemy_id)
{
    if (enemy_id != -1) {
        EnemyResourceSlot *slot = cache->slots;
        int count = cache->slot_count;
        int i;

        for (i = 0; i < count; i++, slot++) {
            int loaded_id = slot->active ? *slot->header->id_ptr : -1;
            if (enemy_id == loaded_id)
                return slot;
        }
    }
    return 0;
}
