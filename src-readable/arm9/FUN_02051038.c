// FUN_02051038 - readable. matched: src/arm9/FUN_02051038.c
/* Exit the current enemy pool state, unlock party actors, and invalidate the area code. */
#include <psz_gameplay_v2.h>

void EnemyPoolMgr_Shutdown(EnemyPoolMgr *pool_mgr)
{
    Gp2_EnemyPoolExitState(pool_mgr);
    Gp2_EnemyPoolUnlockParty(pool_mgr);
    pool_mgr->area_code = ENEMY_POOL_INVALID_AREA;
}
