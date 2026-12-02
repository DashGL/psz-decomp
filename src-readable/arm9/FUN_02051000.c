// FUN_02051000 - readable. matched: src/arm9/FUN_02051000.c
/* Enter an area in the enemy pool manager, triggering a wave transition if flagged active. */
#include <psz_gameplay_v2.h>

#ifdef __cplusplus
extern "C" {
#endif

void EnemyPoolMgr_EnterArea(EnemyPoolMgr *pool_mgr)
{
    int should_trigger;
    pool_mgr->area_code = g_CombatAreaState->area_code;
    should_trigger = GP2_BOOL(g_CombatAreaState->trigger_flag == 1);
    if (should_trigger)
        EnemyPoolMgr_BeginTransition(pool_mgr);
    pool_mgr->active_flag = 1;
    Gp2_EnemyPoolRefresh(pool_mgr);
}

#ifdef __cplusplus
}
#endif
