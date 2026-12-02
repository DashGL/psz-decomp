// FUN_02051bd4 - readable. matched: src/arm9/FUN_02051bd4.c
/* Resolve the enemy slot ID for enemy_idx within the active wave, or -1 if out of range. */
#include <psz_combat.h>

s32 EnemyPoolMgr_GetWaveEnemySlot(EnemyPoolMgr *pool_mgr, s32 enemy_idx)
{
    s32 wave_off = pool_mgr->active_wave;

    if (wave_off != COMBAT_INVALID_INDEX) {
        EnemyWaveRec *wave_tbl = pool_mgr->waves;
        EnemyBlockEntry *block_tbl = pool_mgr->blocks;
        u32 block_idx = pool_mgr->active_block;
        s32 base_wave = block_tbl[block_idx].wave_base_idx;
        s32 rec_idx = base_wave + wave_off;
        EnemyWaveRec *wave_rec = &wave_tbl[rec_idx];

        if (enemy_idx >= 0 && enemy_idx < wave_rec->enemy_count)
            return wave_rec->base_slot + enemy_idx + ENEMY_POOL_WAVE_SLOT_BASE;
    }
    return COMBAT_INVALID_INDEX;
}
