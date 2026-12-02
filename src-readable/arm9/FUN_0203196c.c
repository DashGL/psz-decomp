// FUN_0203196c - readable. matched: src/arm9/FUN_0203196c.c
/* Shut down active stage subsystems, commit the stage key, and release stage managers. */
#include <psz_game_v6.h>

void StageMgr_ShutdownSubsystems(void)
{
    G6Key4 stage_key;
    G6StageCameraMgr *cam_mgr;
    G6VtableObj *selected_cam;

    StageHud_Shutdown(StageHud_GetInstance());
    cam_mgr = g_StageCameraMgr;
    if (cam_mgr) {
        selected_cam = cam_mgr->slots[cam_mgr->selected_idx];
        if (selected_cam)
            G6_VTABLE_CALL_0(selected_cam, 16);
        cam_mgr->active_flags &= ~1u;
        StageCameraMgr_Shutdown(cam_mgr);
    }
    StageKey_Read(&stage_key, &g_StageDataMgr->stage_key_a);
    StageSave_CommitStageKey(StageSave_GetActiveSlot(), &stage_key);
    StageDrop_Shutdown();
    StageUiA_Shutdown(StageUiA_GetInstance());
    StageUiB_Shutdown(StageUiB_GetInstance());
    StageBattle_Shutdown(g_StageBattleMgr);
    if (g_StageMapMgr)
        StageMap_Shutdown(g_StageMapMgr);
    StageMisc_Shutdown();
    MagMgr_GetInstance();
    MagMgr_Shutdown();
    if (g_StageZoneMgr)
        StageZone_Shutdown(g_StageZoneMgr);
    if (g_StageFieldMgr)
        StageField_Shutdown(g_StageFieldMgr);
    StageData_Shutdown(g_StageDataMgr);
}
