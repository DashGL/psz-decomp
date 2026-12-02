// FUN_0207f2b0 - readable. matched: src/arm9/FUN_0207f2b0.c
/* Apply a batch of 4 spawn entries to the EnemySpawnMgr when its zone matches. */
#include <psz_status.h>

void EnemySpawnMgr_HandleB(EnemySpawnMgr *mgr, SpawnBatchDesc *desc)
{
    if (EnemySpawnMgr_MatchZone(mgr, desc->zone_id)) {
        int grp_idx = desc->group_idx;
        int enable_bit = (desc->enable_mode == 1);
        int apply_all = SpawnBatch_ApplyAllBit(desc);
        int slot_idx;

        for (slot_idx = 0; slot_idx < SPAWN_MGR_SUB_COUNT; slot_idx++)
            EnemySpawnMgr_ApplyBits(mgr, grp_idx, desc->entry_ids[slot_idx],
                                    desc->sub_idx, enable_bit, apply_all);
    }
}
