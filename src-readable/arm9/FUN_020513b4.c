// FUN_020513b4 - readable. matched: src/arm9/FUN_020513b4.c
/* Return 1 when both sub-block clear flags (bits 0 and 1) are satisfied for block_idx. */
#include <psz_combat.h>

s32 EnemyPoolMgr_AreAllSubBlocksCleared(EnemyPoolMgr *pool_mgr, s32 block_idx)
{
    s32 sub_idx;

    for (sub_idx = 0; sub_idx < ENEMY_POOL_SUBBLOCK_COUNT; sub_idx++) {
        if (!EnemyPool_IsBlockCleared(pool_mgr, block_idx, sub_idx))
            return 0;
    }
    return 1;
}
