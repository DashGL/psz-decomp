// FUN_02048b14 - readable. matched: src/arm9/FUN_02048b14.c
/* Update a weapon slash/charge effect: bind render callback, track owner bone transform, apply category rot, and fire slash. */
#define G9_USE_ARM_MTX_FULL
#include "psz_game_v9.h"

s32 Effect_UpdateWeaponSlash(G9WeaponSlashEffect *effect)
{
    s32 base_result = G9Effect_UpdateBase(effect);
    MtxFx43 bone_m43;
    MtxFx33 bone_m33;
    VecFx32 world_pos;
    if (!base_result) {
        MtxFx33 rot_a, rot_b;
        void *render_node = effect->render_node;
        if (render_node && !effect->cb_bound) {
            if (effect->use_callback) {
                G9RenderNode_SetCallback(render_node, G9WeaponFx_RenderCallback);
                G9RenderNode_SetUserData(effect->render_node, effect);
            }
            effect->cb_bound = 1;
        }
        if (!effect->locked_flag) {
            G9EntityModelOwner *owner = G9_AS_ENTITY_MODEL_OWNER(G9Actor_GetEntityById(G9_AS_U32(effect->owner_id)));
            if (owner) {
                void *owner_model = owner->model_obj;
                if (owner_model) {
                    MTX_Identity43_(&bone_m43);
                    MTX_Identity33_(&bone_m33);
                    G9Model_GetBoneMatrix(owner_model, effect->bone_idx, &bone_m43, &bone_m33);
                    G9Mtx_TransformOffset(&world_pos, &bone_m43, &bone_m33, &effect->bone_offset);
                    effect->pos = world_pos;
                    if (effect->weapon_cat == G9_WEAPON_FX_CAT_ROT_A) {
                        MTX_Identity33_(&rot_a);
                        G9Mtx_RotY33(&rot_a, g_G9WeaponRotTableA[0].sin_val, g_G9WeaponRotTableA[0].cos_val);
                        MTX_Concat33(&rot_a, &bone_m33, &bone_m33);
                    }
                    if (effect->weapon_cat == G9_WEAPON_FX_CAT_ROT_B) {
                        MTX_Identity33_(&rot_b);
                        G9Mtx_RotY33(&rot_b, g_G9WeaponRotTableB[8].sin_val, g_G9WeaponRotTableB[8].cos_val);
                        MTX_Concat33(&rot_b, &bone_m33, &bone_m33);
                    }
                    effect->orient_mtx = bone_m33;
                }
            }
        }
        if (G9Effect_IsActive(effect) && !effect->locked_flag) {
            if (!effect->skip_slash) {
                s32 cat = effect->weapon_cat;
                if (G9_ENUM_BOOL(cat >= G9_WEAPON_FX_SLASH_MIN && cat <= G9_WEAPON_FX_SLASH_MAX))
                    G9WeaponFx_TriggerSlash(effect);
            }
            effect->locked_flag = 1;
        }
    }
    return base_result;
}
