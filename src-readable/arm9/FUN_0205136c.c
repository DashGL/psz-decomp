// FUN_0205136c - readable. matched: src/arm9/FUN_0205136c.c
/* Return 1 when block_idx has clear flag bit bit_shift set and is not currently locked. */
#include <psz_combat.h>

s32 EnemyPool_IsBlockCleared(EnemyPoolMgr *pool_mgr, s32 block_idx, u32 bit_shift)
{
    if (block_idx >= 0 && block_idx < *pool_mgr->block_count) {
        s32 clear_flags = pool_mgr->blocks[block_idx].clear_flags;

        if (COMBAT_TEST_ENUM_BOOL(clear_flags & (1 << bit_shift))) {
            if (pool_mgr->active_block == block_idx) {
                if (!pool_mgr->locked)
                    return 1;
                return 0;
            }
            return 1;
        }
    }
    return 0;
}
