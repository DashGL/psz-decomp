// FUN_0207f308 - readable. matched: src/arm9/FUN_0207f308.c
/* Forward spawn bit updates when zone_id passes the manager's zone filter. */
#include <psz_status.h>

void EnemySpawnMgr_SetScale(EnemySpawnMgr *mgr, int zone_id, int group_idx,
                            int entry_idx, u32 sub_idx, u32 enable, u32 apply_all)
{
    if (EnemySpawnMgr_MatchZone(mgr, zone_id))
        EnemySpawnMgr_ApplyBits(mgr, group_idx, entry_idx, sub_idx, enable, apply_all);
}
