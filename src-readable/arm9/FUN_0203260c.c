// FUN_0203260c - readable. matched: src/arm9/FUN_0203260c.c
/* Mark the active field block cleared when the local player is alive and enemies cleared. */
#include <psz_scene.h>

extern void *g_LocalPlayerActor;
extern void *g_EnemyPoolMgr;
extern StageFogState *g_StageFogState;

void AreaManager_CheckBlockClear(AreaManagerState *mgr)
{
    int block_idx = mgr->curr_block_idx;
    void *player = g_LocalPlayerActor;

    if (player &&
        !PlayerActor_IsDeadScene(player) &&
        !(mgr->area_flags & AREA_FLAG_CLEARED) &&
        EnemyPool_IsBlockCleared(g_EnemyPoolMgr, block_idx, 0) &&
        StageFog_CheckReady(g_StageFogState, 1))
        mgr->area_flags |= AREA_FLAG_CLEARED;
}
