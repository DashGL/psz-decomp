// FUN_0203ff7c - readable. matched: src/arm9/FUN_0203ff7c.c
/* Return the 3D model (group 0 NSBMD) handle ID at index for enemy_id, or 0xffff. */
#include <psz_enemy.h>

u32 EnemyResourceCache_GetModelId(EnemyResourceCache *cache, int enemy_id, int index)
{
    EnemyResourceSlot *slot = EnemyResourceCache_FindSlot(cache, enemy_id);

    if (slot) {
        int count = slot->header->groups[0].count;
        if (index >= 0 && index < count)
            return slot->group_handles[0][index].res_id;
    }
    return RES_HANDLE_INVALID;
}
