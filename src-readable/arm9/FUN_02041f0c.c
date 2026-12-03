// FUN_02041f0c - readable. matched: src/arm9/FUN_02041f0c.c
/* Draw a 3D model with optional root-motion offset compensation, invoke draw hooks, and sample node matrices. */
#define FB_SELF_02041F0C
#include "psz_arm9_final_b.h"

void RenderModel_DrawAndSampleNodes(FbRenderModel *model)
{
    int rendered = 0, nodes_ok;
    u32 node_idx;
    FbVec3S32 translation;
    FbMat33S32 identity;
    FbMat43S32 node_mtx, rot_mtx;

    if (model->is_loaded && (model->render_flags & 1) && model->model_state != 1) {
        translation = model->translation;
        if (model->render_flags & 4) {
            translation.x = 0;
            translation.y = 0;
            translation.z = 0;
            FbMtx33_Identity(&identity);
            FbG3d_SetTranslate(&translation);
            FbMtx33_Copy(&identity, g_FbG3dCurMtxPtr);
            g_FbG3dState.flags &= ~0xa4u;
            FbG3d_FlushPosition();
            model->render_obj_flags |= 4;
            FbG3d_DrawRenderObj(&model->render_obj_flags);
            FbG3d_GetNodeMtx(&model->render_obj_flags, &node_mtx, &model->extra_rot_cos, 0);
            FbMtx43_Scale(&node_mtx, &node_mtx, model->scale.x, model->scale.y, model->scale.z);
            if (model->render_flags & 8) {
                FbMtx43_Identity(&rot_mtx);
                FbMtx43_RotY(&rot_mtx, model->extra_rot_sin, model->extra_rot_cos);
                FbMtx43_RotY(&rot_mtx, model->rot_sin, model->rot_cos);
            } else {
                FbMtx43_Identity(&rot_mtx);
                FbMtx43_RotY(&rot_mtx, model->rot_sin, model->rot_cos);
            }
            FbMtx43_Concat(&node_mtx, &rot_mtx, &node_mtx);
            model->root_offset.x = node_mtx.m[9];
            model->root_offset.y = 0;
            model->root_offset.z = node_mtx.m[11];
            translation.x = model->translation.x - FB_RM_ULL(model->root_offset.x, model->scale.x);
            translation.y = model->translation.y;
            translation.z = model->translation.z - FB_RM_ULL(model->root_offset.z, model->scale.z);
            model->render_obj_flags &= ~4;
        }
        if (!(model->render_flags & 16)) {
            FbG3d_SetTranslate(&translation);
            FbMtx33_Copy(&model->rot_cos, g_FbG3dCurMtxPtr);
            g_FbG3dState.flags &= ~0xa4u;
            FbG3d_SetScale(&model->scale);
            FbG3d_FlushPosition();
        }
        if (model->pre_draw_cb)
            model->pre_draw_cb(model->pre_draw_ctx);
        FbG3d_DrawRenderObj(&model->render_obj_flags);
        if (model->post_draw_cb)
            model->post_draw_cb(model->post_draw_ctx);
        rendered = 1;
    }

    nodes_ok = 1;
    if (model->node_mtx43 && model->node_mtx33) {
        for (node_idx = 0; node_idx < model->node_count; node_idx++)
            nodes_ok &= FbG3d_GetNodeMtx(&model->render_obj_flags, model->node_mtx43 + node_idx, model->node_mtx33 + node_idx, node_idx);
        if (!(model->render_flags & 4)) {
            model->root_offset.x = model->node_mtx43->m[9] - model->translation.x;
            model->root_offset.y = 0;
            model->root_offset.z = model->node_mtx43->m[11] - model->translation.z;
        }
    }
    model->nodes_valid = nodes_ok & rendered;
}
