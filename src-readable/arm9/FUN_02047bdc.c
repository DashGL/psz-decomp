// FUN_02047bdc - readable. matched: src/arm9/FUN_02047bdc.c
/* Update an effect and, once active, bind its render callback to its owner's target bone and enter attached state 4. */
#define G9_USE_ARM_MTX33
#include "psz_game_v9.h"

s32 Effect_AttachToOwnerBone(G9AttachedEffect *effect)
{
    MtxFx43 bone_m43;
    MtxFx33 bone_m33, rot_m33;
    s32 base_result = G9Effect_UpdateBase(effect);
    if (!base_result) {
        void *owner_model = 0;
        if (G9Effect_IsActive(effect) && effect->render_node && !effect->attached) {
            G9EntityModelOwner *owner;
            G9RenderNode_SetCallback(effect->render_node, G9Effect_RenderCallback);
            G9RenderNode_SetUserData(effect->render_node, effect);
            owner = G9_AS_ENTITY_MODEL_OWNER(G9Actor_GetEntityById(effect->owner_id));
            if (owner)
                owner_model = owner->model_obj;
        }
        if (owner_model) {
            u32 attach_flags = effect->attach_flags;
            if (attach_flags & G9_ATTACH_FLAG_BONE_5)
                G9Model_GetBoneMatrix(owner_model, G9_ATTACH_BONE_ALT_A, &bone_m43, &bone_m33);
            else if (attach_flags & G9_ATTACH_FLAG_BONE_11)
                G9Model_GetBoneMatrix(owner_model, G9_ATTACH_BONE_ALT_B, &bone_m43, &bone_m33);
            else
                G9Model_GetBoneMatrix(owner_model, G9_ATTACH_BONE_DEFAULT, &bone_m43, &bone_m33);
            if (effect->attach_flags & G9_ATTACH_FLAG_ROT_X) {
                MTX_Identity33_(&rot_m33);
                MTX_RotX33_(&rot_m33, g_G9EffectRotSinCos[0], g_G9EffectRotSinCos[1]);
                MTX_Concat33(&rot_m33, &bone_m33, &bone_m33);
            }
            G9Effect_SetState(effect, G9_EFFECT_STATE_ATTACHED);
            effect->attached = 1;
        }
    }
    return base_result;
}
