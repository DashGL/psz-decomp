// FUN_02031704 - readable. matched: src/arm9/FUN_02031704.c
/* Unload catalog banks, text tables, and stage managers when leaving a stage session. */
#include <psz_stage_v4.h>

void StageSession_TeardownSubsystems(void)
{
    void *mgr;
    CatalogDialog_UnloadBanksV4(g_CatalogDialogBanksV4);
    TextTableMgr_ReleaseAllV4();
    StageEventMgr_PauseV4(g_StageEventMgrGlobalV4);
    mgr = g_StageScriptMgrV4;
    if (mgr)
        StageScriptMgr_PauseV4(mgr);
    StageMgr_ResumeGlobalV4();
    AreaManager_ClearMapLayoutV4(g_StageAreaMgrV4);
    mgr = g_GroundZoneMgrV4;
    if (mgr)
        SceneLandManager_StubBV4(mgr);
}
