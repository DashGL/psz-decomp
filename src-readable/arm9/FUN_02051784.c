// FUN_02051784 - readable. matched: src/arm9/FUN_02051784.c
/* Forward event B to the global EnemyPoolMgr singleton if initialized. */
#include <psz_combat.h>

void EnemyPoolMgr_DispatchEventB(void *event_arg)
{
    EnemyPoolMgr *pool_mgr = g_EnemyPoolSlots[1];

    if (pool_mgr)
        EnemyPoolMgr_HandleEventB(pool_mgr, event_arg);
}
