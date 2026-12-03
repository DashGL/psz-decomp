// FUN_02087bdc - readable. matched: src/arm9/FUN_02087bdc.c
/* Update a camera-billboarded gauge effect using the inverted camera matrix, Y dead-band smoothing, and bar width scaling. */
#define G9_USE_ARM_BILLBOARD
#include "psz_game_v9.h"

s32 BillboardGaugeFx_Update(G9BillboardGaugeFx *fx)
{
    MtxFx43 inv_cam;
    MtxFx33 cam_rot;
    VecFx32 cam_pos, world_pos;
    s32 base_result = G9Effect_UpdateBase(fx);
    if (fx->finished)
        return 1;
    if (!base_result) {
        G9BillboardFx_StepParams(fx);
        if (fx->model) {
            G9BillboardModelNode *model;
            s32 prev_y, scale_h, scale_w;
            if (!fx->cb_bound) {
                G9RenderNode_SetCallback(fx->model, G9BillboardFx_PreRender);
                G9RenderNode_SetUserData(fx->model, fx);
                G9RenderNode_SetPostCb(fx->model, G9BillboardFx_PostRender);
                G9RenderNode_SetPostCtx(fx->model, fx);
                fx->cb_bound = 1;
            }
            if (fx->model->g3d_res)
                G9G3dRes_ResetMaterial(fx->model->g3d_res, 0);
            MTX_Inverse43(&g_G9ActiveCamMtx43, &inv_cam);
            MI_Copy36B(&inv_cam, &cam_rot);
            fx->orient_mtx = cam_rot;
            fx->model->orient_mtx = fx->orient_mtx;
            MTX_MultVec43(&fx->world_anchor, &inv_cam, &cam_pos);
            prev_y = fx->smoothed_y;
            {
                s32 hi_bound = prev_y + G9_BILLBOARD_Y_DEADBAND;
                s32 lo_bound = prev_y - G9_BILLBOARD_Y_DEADBAND;
                if (hi_bound > cam_pos.y && lo_bound < cam_pos.y)
                    cam_pos.y = prev_y;
            }
            fx->smoothed_y = cam_pos.y;
            vec3_set(&world_pos, cam_pos.x, cam_pos.y, cam_pos.z);
            fx->pos = world_pos;
            G9Vec3_Copy(&cam_pos, &fx->world_anchor);
            cam_pos.x += fx->x_shift;
            MTX_MultVec43(&cam_pos, &inv_cam, &cam_pos);
            {
                s32 pz = cam_pos.z, py = cam_pos.y, px = cam_pos.x;
                model = fx->model;
                model->pos_x = px;
                model->pos_y = py;
                model->pos_z = pz;
            }
            scale_h = fx->scale_base + fx->scale_extra;
            model = fx->model;
            scale_w = (scale_h * fx->width_ratio) / G9_BILLBOARD_SCALE_DIV;
            model->scale_a_x = scale_w;
            model->scale_b_x = scale_w;
            model->scale_a_y = scale_h;
            model->scale_b_y = scale_h;
            model->scale_a_z = FX32_ONE;
            model->scale_b_z = model->scale_a_z;
        }
    }
    return base_result;
}
