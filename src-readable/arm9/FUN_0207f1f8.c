// FUN_0207f1f8 - readable. matched: src/arm9/FUN_0207f1f8.c
/* Clear active_zone and wipe all tracked bits in the EnemySpawnMgr BitSet. */
#include <psz_status.h>

void EnemySpawnMgr_Reset(EnemySpawnMgr *mgr)
{
    mgr->active_zone = SPAWN_MGR_ZONE_NONE;
    if (mgr->bitset)
        BitSet_ClearAll(mgr->bitset);
}
