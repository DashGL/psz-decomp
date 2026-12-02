// FUN_0207f270 - readable. matched: src/arm9/FUN_0207f270.c
/* Apply a single spawn descriptor to the EnemySpawnMgr when its zone matches. */
#include <psz_status.h>

#pragma opt_propagation off

void EnemySpawnMgr_HandleA(EnemySpawnMgr *mgr, const SpawnSingleDesc *desc)
{
    if (EnemySpawnMgr_MatchZone(mgr, desc->zone_id)) {
        int grp_idx = desc->group_idx;

        EnemySpawnMgr_ApplyBits(mgr, grp_idx, desc->entry_id, desc->sub_idx,
                                desc->enable_mode == 1, 0);
    }
}
