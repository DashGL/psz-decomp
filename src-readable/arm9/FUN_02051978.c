// FUN_02051978 - readable. matched: src/arm9/FUN_02051978.c
/* Forward event C to the global EnemyPoolMgr singleton if initialized. */
#include <psz_combat.h>

void EnemyPoolMgr_DispatchEventC(void *event_arg)
{
    EnemyPoolMgr *pool_mgr = g_EnemyPoolSlotsEvtC[1];

    if (pool_mgr)
        EnemyPoolMgr_HandleEventC(pool_mgr, event_arg);
}
