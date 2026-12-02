// FUN_02051450 - readable. matched: src/arm9/FUN_02051450.c
/* Forward a spawn notification to the global EnemyPoolMgr when the manager exists. */
#include <psz_gameplay_v3.h>

void EnemyPoolMgr_NotifySpawnGlobal(EnemySpawnQueryArg *query)
{
    EnemyPoolMgr *mgr = g_EnemyPoolGlobals.mgr;
    if (mgr)
        EnemyPoolMgr_MarkWaveMember(mgr, query);
}
