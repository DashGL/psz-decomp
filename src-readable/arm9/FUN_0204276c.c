// FUN_0204276c - readable. matched: src/arm9/FUN_0204276c.c
/* Destroy stage sub-managers and release the global StageEventMgr singleton. */
#include <psz_model3d.h>

void StageEventMgr_Destroy(void)
{
    StageEventMgr *mgr;

    EnemyPoolMgr_Destroy();
    StageSubMgr_Destroy();
    mgr = g_StageEventMgr;
    if (mgr) {
        PSZ_M3D_SAFE_DELETE(mgr);
        g_StageEventMgr = 0;
    }
}
