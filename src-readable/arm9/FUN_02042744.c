// FUN_02042744 - readable. matched: src/arm9/FUN_02042744.c
/* Initialize stage sub-managers and allocate the global StageEventMgr singleton. */
#include <psz_model3d.h>

s32 StageEventMgr_Create(void)
{
    StageEventMgr *mgr;

    StageSubMgr_Create();
    EnemyPoolMgr_Create();
    mgr = psz_new(STAGE_EVENT_MGR_BYTES);
    if (mgr) {
        mgr->tick = 0;
        StageEventMgr_ClearSlots(mgr);
    }
    g_StageEventMgr = mgr;
    return 1;
}
