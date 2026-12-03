// FUN_0204bb8c - readable. matched: src/arm9/FUN_0204bb8c.c
/* Test whether an effect lies within camera draw distance after filtering excluded G3D resource IDs and resolving its world position. */
#define G9_USE_ARM_CRT_CLEAR
#define G9_USE_ARM_G3D_ID
#include "psz_game_v9.h"

s32 Effect_IsWithinDrawRange(G9CullCheckEffect *effect)
{
    VecFx32 check_pos, node_copy, loc_a;
    MtxFx43 bone_m43_a;
    MtxFx33 bone_m33_a;
    s32 in_range = 0;
    VecFx32 xform_a, loc_b;
    MtxFx43 bone_m43_b;
    MtxFx33 bone_m33_b;
    u32 max_dist_sq = G9_AS_FX_MGR_CULL(G9FxMgr_GetInstance())->max_dist_sq;
    u32 rule_desc[5];
    VecFx32 tmp_a, tmp_b, tmp_c;
    G9CullRenderNode *render_node;
    check_pos = effect->pos;
    render_node = effect->render_node;
    if (render_node) {
        s32 can_cull = 1;
        if (render_node->g3d_res) {
            s32 res_id = G9G3dRes_GetId(render_node->g3d_res, 0);
            if (res_id == 40 || res_id == 42 || res_id == 43 || res_id == 44 || res_id == 56
                || res_id == 61 || res_id == 62 || res_id == 63)
                can_cull = 0;
            G9GameFlow_CopyRuleDesc(rule_desc, g_G9GameFlowCtx);
            if (G9PartyRule_IsPvpBlocked(rule_desc) && res_id == 41)
                can_cull = 0;
        }
        if (can_cull) {
            node_copy = effect->render_node->node_pos;
            vec3_copy(&tmp_a, &node_copy);
            check_pos = tmp_a;
            if (effect->flags & G9_EFFECT_FLAG_FOLLOW_OWNER) {
                G9EntityModelOwner *owner = G9_AS_ENTITY_MODEL_OWNER(G9Actor_GetEntityById(G9_AS_U32(effect->owner_id)));
                if (owner) {
                    crt_clear(G9_AS_U8_PTR(&loc_a), sizeof(VecFx32));
                    if (effect->attach_bone == ~0u) {
                        G9Vec3_Copy(&loc_a, &owner->pos);
                        loc_a.x += effect->pos.x;
                        loc_a.y += effect->pos.y;
                        loc_a.z += effect->pos.z;
                    } else if (owner->model_obj) {
                        G9Model_GetBoneMatrix(owner->model_obj, effect->attach_bone, &bone_m43_a, &bone_m33_a);
                        G9Mtx_TransformOffset(&xform_a, &bone_m43_a, &bone_m33_a, &effect->pos);
                        loc_a.x = xform_a.x;
                        loc_a.y = xform_a.y;
                        loc_a.z = xform_a.z;
                    }
                    vec3_copy(&tmp_b, &loc_a);
                    check_pos = tmp_b;
                }
            } else if (effect->attach_bone != ~0u) {
                G9EntityModelOwner *owner = G9_AS_ENTITY_MODEL_OWNER(G9Actor_GetEntityById(G9_AS_U32(effect->owner_id)));
                if (owner) {
                    void *owner_model = owner->model_obj;
                    if (owner_model) {
                        crt_clear(G9_AS_U8_PTR(&loc_b), sizeof(VecFx32));
                        G9Model_GetBoneMatrix(owner_model, effect->attach_bone, &bone_m43_b, &bone_m33_b);
                        vec3_set(&tmp_c, bone_m43_b.m[3][0], bone_m43_b.m[3][1], bone_m43_b.m[3][2]);
                        check_pos = tmp_c;
                    }
                }
            }
            if (max_dist_sq > G9FxMgr_DistSqToCam(G9FxMgr_GetInstance(), &check_pos))
                in_range = 1;
        }
    }
    return in_range;
}
