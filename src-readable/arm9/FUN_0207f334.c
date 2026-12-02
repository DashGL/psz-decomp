// FUN_0207f334 - readable. matched: src/arm9/FUN_0207f334.c
/* Return 1 if zone filtering is disabled or zone_id matches active_zone. */
#include <psz_status.h>

int EnemySpawnMgr_MatchZone(EnemySpawnMgr *mgr, int zone_id)
{
    if (mgr->check_zone) {
        if (mgr->active_zone < 0 || zone_id != mgr->active_zone)
            return 0;
    }
    return 1;
}
