// FUN_0203f8b8 - readable. matched: src/arm9/FUN_0203f8b8.c
/* Reset a 52-byte EnemyResourceSlot to empty (enemy_id = -1, all handles NULL). */
#include <psz_enemy.h>

EnemyResourceSlot *EnemyResourceSlot_Reset(EnemyResourceSlot *slot)
{
    int i;

    slot->narc = 0;
    slot->header = 0;
    slot->active = 0;
    slot->enemy_id = -1;
    for (i = 0; i < ENEMY_RES_GROUP_COUNT; i++)
        slot->group_handles[i] = 0;
    slot->sub_resources = 0;
    return slot;
}
