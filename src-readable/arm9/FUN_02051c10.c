// FUN_02051c10 - readable. matched: src/arm9/FUN_02051c10.c
/* Return the enemy count of the currently active wave, or 0 when no wave is active. */
#include <psz_combat.h>

s32 EnemyPoolMgr_GetWaveEnemyCount(EnemyPoolMgr *pool_mgr)
{
    s32 wave_off = pool_mgr->active_wave;

    if (wave_off != COMBAT_INVALID_INDEX) {
        EnemyWaveRec *wave_tbl = pool_mgr->waves;
        EnemyBlockEntry *block_tbl = pool_mgr->blocks;
        u32 block_idx = pool_mgr->active_block;
        u32 base_wave = block_tbl[block_idx].wave_base_idx;
        s32 rec_idx = base_wave + wave_off;

        return wave_tbl[rec_idx].enemy_count;
    }
    return 0;
}
