// FUN_020315e8 - readable. matched: src/arm9/FUN_020315e8.c
/* Run one field gameplay frame: update terrain, flow, scripts, lighting, HUD, active camera, and audio sync. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 FieldFrame_UpdateAll(void)
{
    G9AreaKey4 area_key;
    G9AudioStatePair unused_pair;
    s32 is_lobby, field_active;
    G9SceneCamMgr *cam_mgr;
    if (g_G9StageTerrainMgr)
        G9StageTerrain_Update(g_G9StageTerrainMgr);
    G9GameFlow_Step(g_G9GameFlowCtx);
    G9StageRender_Step();
    if (g_G9StageScriptMgr)
        G9StageScript_Update(g_G9StageScriptMgr);
    G9Lighting_Update(g_G9LightingMgr);
    G9GameFlow_ReadAreaKey(&area_key, G9_AS_GAME_FLOW_HDR(g_G9GameFlowCtx)->area_key_src);
    is_lobby = (area_key.bytes[0] == 0);
    field_active = G9GameFlow_IsFieldActive(g_G9GameFlowCtx);
    if (field_active) {
        G9FieldCtrl_PreUpdate(G9FieldCtrl_GetInstance());
        G9StageBgm_SetArea(g_G9StageBgmMgr, area_key.bytes[1]);
        G9AreaEventMgr_ApplyKey(G9AreaEventMgr_GetInstance(), &area_key);
        G9HudOverlay_Update(G9HudOverlay_GetInstance());
        G9DamageNumMgr_Update(G9DamageNumMgr_GetInstance());
        G9FieldCtrl_PostUpdate(G9FieldCtrl_GetInstance());
    }
    G9QuestHud_Update(G9QuestHud_GetInstance());
    G9DamageNumMgr_Flush(G9DamageNumMgr_GetInstance());
    G9ItemParam_SetLobbyMode(is_lobby);
    G9NetSession_Tick();
    cam_mgr = G9_AS_SCENE_CAM_MGR(g_G9ModelMgr);
    if (cam_mgr) {
        void *active_cam = cam_mgr->cameras[cam_mgr->active_cam_idx];
        if (active_cam)
            G9_CAM_CALL_UPDATE17(active_cam);
    }
    G9AudioStatePair *audio_src = &G9_AS_GAME_FLOW_HDR(g_G9GameFlowCtx)->audio_pair;
    G9VolAudioStatePair audio_copy;
    s32 state_a = audio_src->state_a;
    audio_copy.state_a = state_a;
    audio_copy.state_b = audio_src->state_b;
    G9AudioSync_SubmitState(g_G9AudioSyncBuf, state_a);
    return field_active;
}

#ifdef __cplusplus
}
#endif
