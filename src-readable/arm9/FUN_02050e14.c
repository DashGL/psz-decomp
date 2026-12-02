// FUN_02050e14 - readable. matched: src/arm9/FUN_02050e14.c
/* Allocate and construct the EnemyPoolMgr singleton, storing it in g_EnemyPoolSlots[1]. */
#include <psz_combat.h>

s32 EnemyPoolMgr_CreateSingleton(void)
{
    EnemyPoolMgr *pool_mgr = psz_new(ENEMY_POOL_OBJ_BYTES);

    if (pool_mgr)
        pool_mgr = EnemyPoolMgr_Ctor(pool_mgr);
    g_EnemyPoolSlots[1] = pool_mgr;
    return 1;
}
