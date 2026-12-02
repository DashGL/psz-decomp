// FUN_020514c4 - readable. matched: src/arm9/FUN_020514c4.c
/* Forward event A to the global EnemyPoolMgr singleton if initialized. */
#include <psz_combat.h>

void EnemyPoolMgr_DispatchEventA(void *event_arg)
{
    EnemyPoolMgr *pool_mgr = g_EnemyPoolSlotsEvtA[1];

    if (pool_mgr)
        EnemyPoolMgr_HandleEventA(pool_mgr, event_arg);
}
