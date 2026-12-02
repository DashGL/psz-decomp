// FUN_02051358 - readable. matched: src/arm9/FUN_02051358.c
/* Transition the EnemyPoolMgr state machine by exiting the current state and entering next_state. */
#include <psz_combat.h>

void EnemyPoolMgr_ChangeState(EnemyPoolMgr *pool_mgr, s32 next_state)
{
    EnemyPoolMgr_ExitState(pool_mgr);
    EnemyPoolMgr_EnterState(pool_mgr, next_state);
}
