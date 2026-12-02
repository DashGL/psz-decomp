// FUN_02044dec - readable. matched: src/arm9/FUN_02044dec.c
/* Update an attached 3D model from its parent bone matrix if bound, flush transforms, and draw it. */
#include <psz_stage_v5.h>

void AttachedModel3D_DrawV5(AttachedModel3DV5 *model)
{
    MtxFx43 bone_m43;
    MtxFx33 bone_m33;
    AttachedOwnerV5 *owner = model->owner;
    s32 is_visible = 1;
    s32 bone_idx;
    void *cb_fn;

    if (owner)
        is_visible = owner->is_visible;
    if (!is_visible || !model->render_obj || !(model->render_flags & G3D_DRAW_FLAG_VISIBLE))
        return;

    bone_idx = model->attach_bone_idx;
    if (bone_idx != STAGE_V5_HANDLE_NONE && model->parent_model) {
        G3d_GetNodeWorldMtxV5(model->parent_model, &bone_m43, &bone_m33, bone_idx);
        model->pos.x = bone_m43.m[3][0];
        model->pos.y = bone_m43.m[3][1];
        model->pos.z = bone_m43.m[3][2];
        model->basis = bone_m33;
    }

    G3d_SetCurTransV5(&model->pos);
    MI_Copy36B(&model->basis, g_G3dCurMtxV5);
    g_G3dStateWordsV5[0x7c / 4] &= ~G3D_MTX_CLEAR_MASK;
    G3d_SetCurScaleV5(&model->scale);
    G3d_FlushMtxV5();

    cb_fn = model->pre_draw_cb;
    if (cb_fn)
        STAGE_V5_CALL_CB(cb_fn, model->pre_draw_arg);
    G3d_DrawRenderObjV5(model->g3d_obj);
    cb_fn = model->post_draw_cb;
    if (cb_fn)
        STAGE_V5_CALL_CB(cb_fn, model->post_draw_arg);
}
