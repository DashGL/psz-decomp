// FUN_02032f3c - readable. matched: src/arm9/FUN_02032f3c.c
/* Compute the remaining spawn quota for a zone and spawn slot in active field mode. */
#include <psz_stage_v5.h>

s32 StageMapMgr_GetSpawnQuotaV5(StageAreaMgrV5 *area_mgr, u32 zone_id, u32 spawn_arg)
{
    void *zone_ptr;

    if (STAGE_V5_IS_EQ_BOOL(area_mgr->area_id[0], 1)) {
        zone_ptr = StageAreaMgr_FindZoneV5(area_mgr, zone_id);
        if (zone_ptr && StageZone_CheckSpawnFlagV5(zone_ptr, spawn_arg, STAGE_SPAWN_FLAG_CHECK)) {
            s32 remaining = 0;
            if (StageZone_CheckSpawnFlagV5(zone_ptr, spawn_arg, STAGE_SPAWN_FLAG_UNIQUE)) {
                if (!EnemyMgr_CountActiveV5(g_StageEnemyMgrV5, zone_id, 0))
                    return 1;
                return remaining;
            }
            if (StageZone_CheckSpawnFlagV5(zone_ptr, spawn_arg, STAGE_SPAWN_FLAG_DOUBLE))
                remaining += 2;
            else
                remaining += 1;
            remaining -= StageMapMgr_CountSpawnedV5(StageMapMgr_GetInstanceV5(), zone_id, spawn_arg);
            if (remaining < 0)
                return 0;
            return remaining;
        }
    }
    return 0;
}
