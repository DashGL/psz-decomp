// FUN_0204c048 - readable. matched: src/arm9/FUN_0204c048.c
/* Update an effect's animation frame, rotation matrix copy, and owner-or-bone-relative world translation in G3D. */
#include "psz_game_v9.h"

void Effect_UpdateRenderTransform(G9AttachedEffect *effect)
{
    VecFx32 world_pos;
    MtxFx43 bone_m43;
    MtxFx33 bone_m33;
    if (!effect)
        return;
    {
        G9RenderNodeG3d *render_node = effect->render_node;
        if (!render_node)
            return;
        {
            s32 g3d_handle = render_node->g3d_handle;
            s32 anim_frame = effect->anim_frame;
            if (anim_frame >= 0)
                G9G3dObj_SetFrame(g3d_handle, anim_frame);
        }
    }
    if (effect->effect_flags & G9_EFFECT_FLAG_COPY_MTX) {
        MI_Copy36B(effect->rot_mtx_buf, g_G9G3dBaseMtx);
        g_G9G3dStateWords[G9_G3D_STATE_FLAG_IDX] &= ~G9_G3D_STATE_CLEAR_MASK;
        G9G3d_FlushTransform();
    }
    if (effect->effect_flags & G9_EFFECT_FLAG_FOLLOW_OWNER) {
        G9EntityModelOwner *owner = G9_AS_ENTITY_MODEL_OWNER(G9Actor_GetEntityById(effect->owner_id));
        if (owner) {
            s32 bone_idx = effect->attach_bone;
            if (bone_idx == -1) {
                G9Vec3_Copy(&world_pos, &owner->pos);
                world_pos.x += effect->local_offset.x;
                world_pos.y += effect->local_offset.y;
                world_pos.z += effect->local_offset.z;
            } else if (owner->model_obj) {
                VecFx32 xform_pos;
                G9Model_GetBoneMatrix(owner->model_obj, G9_AS_U32(bone_idx), &bone_m43, &bone_m33);
                G9Mtx_TransformOffset(&xform_pos, &bone_m43, &bone_m33, &effect->local_offset);
                world_pos.x = xform_pos.x;
                world_pos.y = xform_pos.y;
                world_pos.z = xform_pos.z;
            }
            G9G3d_SetTranslate(&world_pos);
            G9G3d_FlushTransform();
        }
    }
}
