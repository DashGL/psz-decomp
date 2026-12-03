// FUN_020b8118 - readable. matched: src/arm9/FUN_020b8118.c
/* Project a 3D world position into 2D DS viewport pixel coordinates, returning -1 when clipped or behind camera. */
#include "psz_game_v10.h"

#pragma always_inline on

int Screen_ProjectWorldTo2D(const VecFx32 *world_pos, s32 *out_x, s32 *out_y)
{
    VecFx32 view_pt;
    MtxFx44 clip_mtx;
    u32 vp_left, vp_bottom, vp_right, vp_top;
    G10VolMtx44Ptr proj = G10_AS_VOL_MTX44(G10_ProjMatrix44);
    s32 clip_x, clip_y, norm_x, norm_y;
    s64 inv_w;
    int status;

    G10_GX_WRITE_MMIO(G10_GX_MTX_MODE_REG, 0);
    MTX_MultVec43(world_pos, &G10_ViewMatrix43, &view_pt);
    FX_InvAsync(G10_Mtx44DotCol(&view_pt, proj, 3));
    clip_x = G10_Mtx44DotCol(&view_pt, proj, 0);
    clip_y = G10_Mtx44DotCol(&view_pt, proj, 1);
    inv_w = FX_GetDivResultFx64c();
    norm_x = (G10_FxMul32x64c(clip_x, inv_w) + FX32_ONE) / 2;
    norm_y = (G10_FxMul32x64c(clip_y, inv_w) + FX32_ONE) / 2;
    if (norm_x < 0 || norm_y < 0 || norm_x > FX32_ONE || norm_y > FX32_ONE)
        status = -1;
    else {
        G10CameraMgr *cam_mgr = G10_CamMgrDat;
        s32 *cam_words = G10_CAM_PERSP_WORDS(cam_mgr->cameras[cam_mgr->active_idx]);
        G10_MtxPerspectiveCustom(cam_words[1], cam_words[2], cam_words[3], cam_words[4], cam_words[5], FX32_ONE, 1, &clip_mtx);
        if (G10_Mtx44DotCol(&view_pt, &clip_mtx, 2) < 0)
            return -1;
        status = 0;
    }
    G10_G2dGetViewport(&vp_left, &vp_bottom, &vp_right, &vp_top);
    {
        s32 width = G10_AS_S32(vp_right - vp_left);
        s32 height = G10_AS_S32(vp_top - vp_bottom);
        *out_x = G10_AS_S32(vp_left) + ((norm_x * width + FX32_HALF) >> FX32_SHIFT);
        *out_y = G10_AS_S32(G10_DS_SCREEN_MAX_Y - vp_bottom) - ((norm_y * height + FX32_HALF) >> FX32_SHIFT);
    }
    G10_GX_WRITE_MMIO(G10_GX_MTX_PUSH_REG, 1);
    return status;
}
