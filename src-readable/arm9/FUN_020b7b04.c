// FUN_020b7b04 - readable. matched: src/arm9/FUN_020b7b04.c
/* Upload the stage orthographic projection and look-at view matrices and clear dirty flags. */
#include <psz_engine_v5.h>

void StageCamera_ApplyOrthoAndLookAt(StageCameraCfg *cam_cfg)
{
    MTX_OrthoW(g_StageOrthoBounds[3], g_StageOrthoBounds[2],
               g_StageOrthoBounds[1], g_StageOrthoBounds[0],
               STAGE_CAM_NEAR_FX, STAGE_CAM_FAR_FX, STAGE_CAM_SCALE_W,
               &g_StageProjMtx);
    g_StageRenderState.dirty_mask &= ~STAGE_RENDER_MASK_PROJ;
    Vec3_CopyAlt(&g_StageCamEye, &cam_cfg->eye);
    Vec3_CopyAlt(&g_StageCamUp, &cam_cfg->up);
    Vec3_CopyAlt(&g_StageCamTarget, &cam_cfg->target);
    MTX_LookAt(&cam_cfg->eye, &cam_cfg->up, &cam_cfg->target, &g_StageViewMtx);
    g_StageRenderState.dirty_mask &= ~STAGE_RENDER_MASK_VIEW;
}
