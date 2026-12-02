// FUN_0204a34c - readable. matched: src/arm9/FUN_0204a34c.c
/* Tick a camera-tracking effect node and place its model relative to the active camera with heading offset. */
#include <psz_stage_v4.h>

s32 FxCameraOffsetNode_Update(AuraFxBaseV4 *node)
{
    s32 finished = AuraFxBase_UpdateBillboard(node);
    if (!finished) {
        StageResMgrV4 *res_mgr = STAGE_V4_GET_RES_MGR();
        if (res_mgr) {
            StageCameraNodeV4 *cam = res_mgr->cameras[res_mgr->active_cam_idx];
            if (cam) {
                s16 offsets[2];
                VecFx32 cam_pos;
                offsets[1] = 0;
                offsets[0] = 0;
                FxHeading_GetTargetsV4(AuraFxMgr_GetInstanceV4(), &offsets[1], &offsets[0]);
                cam_pos = cam->pos;
                cam_pos.x += STAGE_V4_NEG_SCALE2_FX32(offsets[1]);
                cam_pos.z += STAGE_V4_NEG_SCALE2_FX32(offsets[0]);
                PlayerBase_SetPosV4(node->model_obj, cam_pos.x, cam_pos.y, cam_pos.z);
            }
        }
    }
    return finished;
}
