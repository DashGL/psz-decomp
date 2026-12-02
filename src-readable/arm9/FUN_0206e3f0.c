// FUN_0206e3f0 - readable. matched: src/arm9/FUN_0206e3f0.c
/* Instantiate an enemy or boss by ID (0..68) via the Slot-1 overlay factory
 * table g_EnemyFactoryTable (1-to-1 with g_EnemyNames at 0x020f9e6c). */
#include <psz_core.h>

#define g_EnemyFactoryTable D_020f24c0
extern EnemyFactoryFn D_020f24c0[ENEMY_TYPE_COUNT];

u32 Enemy_Create(void *manager, int enemy_id)
{
    if (enemy_id >= 0 && enemy_id < ENEMY_TYPE_COUNT)
        return g_EnemyFactoryTable[enemy_id](manager, enemy_id);
    return 0;
}
