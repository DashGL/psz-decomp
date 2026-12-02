// FUN_0207f1e4 - readable. matched: src/arm9/FUN_0207f1e4.c
/* Reset enemy spawn state and bind the manager to the entered zone id. */
#include <psz_status.h>

void EnemySpawnMgr_OnEnter(EnemySpawnMgr *mgr, const SpawnZoneKey *key)
{
    EnemySpawnMgr_Reset(mgr);
    mgr->active_zone = key->zone_id;
}
