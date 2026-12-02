// FUN_02095ee8 - readable. matched: src/arm9/FUN_02095ee8.c
/* Store raw_yaw on the preview model and update its Y-rotation matrix from the sin/cos table. */
#include <psz_msg_ui.h>

void PreviewModelMgr_SetYaw(PreviewModelMgr *mgr, u32 raw_yaw)
{
    PreviewModelObj *preview_obj = mgr->model;

    if (preview_obj) {
        int lut_idx;

        preview_obj->yaw = raw_yaw;
        lut_idx = preview_obj->yaw >> UI_SINCOS_ANGLE_SHIFT;
        Model3D_SetRotYFromSinCos(&preview_obj->rot_mtx, g_UiSinCosTable[lut_idx * 2], g_UiSinCosTable[lut_idx * 2 + 1]);
    }
}
