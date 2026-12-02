// FUN_02047440 - readable. matched: src/arm9/FUN_02047440.c
/* Tick an aura FX node and align its billboard pitch/yaw rotation matrix to the active stage camera. */
#include <psz_stage_v4.h>

s32 AuraFxBase_UpdateBillboard(AuraFxBaseV4 *node)
{
    s32 finished = AuraFxNode_BaseTickV4(node);
    if (!finished) {
        u32 node_flags = node->flags;
        if (node_flags & STAGE_FX_FLAG_BILLBOARD_MASK) {
            StageResMgrV4 *res_mgr = STAGE_V4_GET_RES_MGR();
            if (res_mgr) {
                StageCameraNodeV4 *cam = res_mgr->cameras[res_mgr->active_cam_idx];
                if (cam) {
                    TechEffectModelV4 *model;
                    if (node_flags & STAGE_FX_FLAG_BILLBOARD_PITCH) {
                        node->rot_x = STAGE_ANGLE_FULL_CIRCLE - cam->pitch;
                        Effect_UpdateRotMtxV4(node);
                    }
                    if (node->flags & STAGE_FX_FLAG_BILLBOARD_YAW) {
                        node->rot_y = cam->yaw;
                        Effect_UpdateRotMtxV4(node);
                    }
                    model = node->model_obj;
                    if (model)
                        model->rot_mtx = node->rot_mtx;
                }
            }
        }
    }
    return finished;
}
