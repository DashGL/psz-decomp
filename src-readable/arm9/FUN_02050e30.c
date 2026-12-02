// FUN_02050e30 - readable. matched: src/arm9/FUN_02050e30.c
/* Destroy the global EnemyPoolMgr instance, release its record table, and clear the global pointer. */
#include <psz_gameplay_v3.h>

void EnemyPoolMgr_DestroyGlobal(void)
{
    EnemyPoolMgr *mgr = g_EnemyPoolGlobals.mgr;
    GP3_SAFE_DELETE(mgr,
                    Gp3_EnemyPoolMgrCleanup(mgr); Gp3_NetRecordTableRelease(mgr->record_table); psz_delete(mgr),
                    g_EnemyPoolGlobals.mgr = 0);
}
