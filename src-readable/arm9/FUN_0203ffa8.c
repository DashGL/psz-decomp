// FUN_0203ffa8 - readable. matched: src/arm9/FUN_0203ffa8.c
/* Return the 3D resource handle ID for enemy_id, resource kind, and index, or 0xffff. */
#include <psz_enemy.h>

#define g_EnemyResKindToGroup D_020ed444
extern u32 D_020ed444[];

u32 EnemyResourceCache_GetResourceId(EnemyResourceCache *cache, int enemy_id, int kind, int index)
{
    EnemyResourceSlot *slot = EnemyResourceCache_FindSlot(cache, enemy_id);

    if (slot) {
        u32 group = g_EnemyResKindToGroup[kind];
        EnemyResGroupDesc *groups = slot->header->groups;
        int count = groups[group].count;

        if (index >= 0 && index < count)
            return slot->group_handles[group][index].res_id;
    }
    return RES_HANDLE_INVALID;
}
