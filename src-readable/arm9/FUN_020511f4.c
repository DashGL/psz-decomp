// FUN_020511f4 - readable. matched: src/arm9/FUN_020511f4.c
/* Look up an 8-byte wave group record by 4-based wave ID, or return null if out of range. */
#include <psz_gameplay_v2.h>

EnemyWaveGroupRec *EnemyPoolMgr_GetWaveGroup(EnemyPoolMgr *pool_mgr, u32 wave_id)
{
    s32 slot_idx = GP2_TO_S32(wave_id - ENEMY_POOL_WAVE_ID_BASE);
    if (slot_idx >= 0 && slot_idx < *pool_mgr->wave_count_ptr)
        return &pool_mgr->wave_tbl[slot_idx];
    return 0;
}
