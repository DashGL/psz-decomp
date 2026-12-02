// FUN_020512a8 - readable. matched: src/arm9/FUN_020512a8.c
/* Exit the current enemy pool state and transition to state 1 (idle) or state 2 (pending group). */
#include <psz_gameplay_v2.h>

void EnemyPoolMgr_BeginTransition(EnemyPoolMgr *pool_mgr)
{
    if (pool_mgr->pending_group == ENEMY_POOL_STATE_NONE) {
        Gp2_EnemyPoolExitState(pool_mgr);
        EnemyPoolMgr_SetState(pool_mgr, 1);
    } else {
        pool_mgr->transition_flag = 1;
        Gp2_EnemyPoolExitState(pool_mgr);
        EnemyPoolMgr_SetState(pool_mgr, 2);
    }
}
