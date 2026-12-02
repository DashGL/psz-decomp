// FUN_02047538 - readable. matched: src/arm9/FUN_02047538.c
/* Tick a billboard aura effect and align its model position and Y-rotation to the active camera. */
#include <psz_stage_v5.h>

s32 AuraFx_SyncBillboardCamV5(AuraFxBaseV5 *fx)
{
    s32 finished = AuraFx_TickBaseV5(fx);

    if (!finished) {
        FxZoneMgrV5 *zone_mgr = FX_V5_GET_ZONE_MGR_UPPER();
        if (zone_mgr) {
            FxCamObjV5 *cam = zone_mgr->cams[zone_mgr->active_idx];
            if (cam) {
                s16 dir_pair[2];
                VecFx32 world_pos;
                FxModelObjV5 *fx_model;

                dir_pair[1] = 0;
                dir_pair[0] = 0;
                WeaponFxMgr_GetCamDirV5(WeaponFxMgr_GetInstanceV5(), &dir_pair[1], &dir_pair[0]);
                world_pos = cam->eye_pos;
                world_pos.x += FX_V5_CAM_OFFSET_MUL(dir_pair[1]);
                world_pos.z += FX_V5_CAM_OFFSET_MUL(dir_pair[0]);
                Model3D_SetPosXYZV5(fx->model, world_pos.x, world_pos.y - FX_V5_CAM_Y_OFFSET, world_pos.z);
                fx_model = fx->model;
                fx_model->yaw = cam->yaw;
                {
                    u32 lut_idx = fx_model->yaw >> CAMERA_ANGLE_SHIFT;
                    Mtx33_RotYRawV5(&fx_model->rot_mtx, FX_V5_SINCOS_UPPER(2 * lut_idx), FX_V5_SINCOS_UPPER(2 * lut_idx + 1));
                }
            }
        }
    }
    return finished;
}
