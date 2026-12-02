// FUN_020b1f48 - readable. matched: src/arm9/FUN_020b1f48.c
/* Perform one-shot teardown of a stage projectile's child effects, audio channel, camera view, and cleanup. */
#include <psz_ui_v6.h>

void StageProjFx_CleanupOnce(StageProjFxObj *proj)
{
    if (!proj->cleaned_up) {
        s32 child_idx;
        void *fx_mgr;
        StageSceneMgrObj *scene_mgr;

        proj->cleaned_up = 1;
        for (child_idx = 0; child_idx < STAGE_PROJ_CHILD_FX_COUNT; child_idx++) {
            void *child = proj->child_fx[child_idx];
            if (child) {
                UiV6_StageFxReleaseChild(child);
                proj->child_fx[child_idx] = 0;
            }
        }
        UiV6_AudioStopChannel(0, proj->owner_id);
        UiV6_ProjClearSubA(proj);
        UiV6_ProjClearSubB(proj);
        fx_mgr = g_StageProjEffectMgr;
        if (fx_mgr) {
            UiV6_EffectMgrStopSlotA(fx_mgr, proj->effect_slot);
            UiV6_EffectMgrStopSlotB(fx_mgr, proj->effect_slot);
        }
        scene_mgr = g_SceneMgrUnk;
        if (scene_mgr) {
            StageCamObj *cam = scene_mgr->cameras[scene_mgr->active_cam_idx];
            if (cam)
                cam->vtbl->reset_view(cam, STAGE_PROJ_CAM_RESET_DIST);
        }
        UiV6_ProjFinalizeCleanup(proj);
    }
}
