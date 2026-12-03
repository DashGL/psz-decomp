// FUN_02048950 - readable. matched: src/arm9/FUN_02048950.c
/* Initialize an attached beam effect, configure its circle hitbox and team mask, and sample owner joint pose. */
#define FB_SELF_02048950
#include "psz_arm9_final_b.h"

void EffectBeam_InitAttached(char *fx, char *desc_in, u32 joint_idx, u32 beam_arg, u32 color_kind)
{
    u32 planar[2], shape[9];
    FbTransform43 node_mtx;
    FbMat33U32 node_rot;
    FbVec3U32 attached_pos;
    char *owner, *model;

    FbFxBase_Init(fx, desc_in, 1);
    FbMat33U32 turn_mtx;
    FB_LP_U32(fx, 260) = joint_idx;
    FB_FX_VEC3_OFF(fx, 264) = FB_FX_VEC3_OFF(desc_in, 32);
    FB_LP_U32(fx, 276) = 0;
    FB_LP_U32(fx, 284) = beam_arg;
    FB_LP_U16(fx, 288) = FB_LP_U16(fx, 106);

    planar[0] = FB_LP_U32(fx, 92);
    planar[1] = FB_LP_U32(fx, 100);
    FbColShape_InitCircle(shape, planar, 409);
    FbColDesc_Init(FB_ADD_BYTES(fx, 312));
    FbColShape_Copy(FB_ADD_BYTES(fx, 324), shape);
    FB_LP_U32(fx, 320) = 4096;
    FB_LP_U32(fx, 364) = 1;
    FB_LP_U32(fx, 368) = 6;
    FB_LP_U32(fx, 372) = 0;
    if (FbEntity_IsValidPlayer(FB_LP_U32(fx, 232))) {
        FB_LP_U32(fx, 364) = 1;
        FB_LP_U32(fx, 368) = 6;
    }
    if (FbEntity_IsValidAttacker(FB_LP_U32(fx, 232))) {
        FB_LP_U32(fx, 364) = 2;
        FB_LP_U32(fx, 368) = 1;
    }
    FB_LP_U32(fx, 376) = 0;
    FB_LP_U32(fx, 380) = FB_LP_U32(fx, 232);
    FB_LP_U32(fx, 280) = 0;
    if (FB_S32_AT(desc_in, 84) == 50)
        FB_LP_U32(fx, 280) = 1;
    if (FB_S32_AT(desc_in, 84) == 51) {
        FB_LP_U32(fx, 72) = ~0u;
        FB_LP_U32(fx, 228) &= ~2u;
    }

    owner = FbEntity_LookupById(FB_LP_U32(fx, 232));
    if (owner) {
        model = FB_LP_PTR(owner, 140);
        if (model) {
            FbMtx43_Identity(&node_mtx);
            FbMtx33_Identity(&node_rot);
            FbModel_GetNodeTransform(model, FB_LP_U32(fx, 260), &node_mtx, &node_rot);
            FbFx_ComputeAttachedPos(&attached_pos, &node_mtx, &node_rot, FB_ADD_BYTES(fx, 264));
            FB_FX_VEC3_OFF(fx, 92) = attached_pos;
            FB_FX_MAT33_AT(fx, 112) = node_rot;
        }
    }

    if (FB_LP_U32(fx, 152) == ~0u) {
        FbMtx33_Identity(&turn_mtx);
        FbMtx33_RotY(&turn_mtx, g_FbTrigTable270[0], g_FbTrigTable270[1]);
        FbMtx33_Concat(&turn_mtx, FB_ADD_BYTES(fx, 112), FB_ADD_BYTES(fx, 112));
        fb_copy_mat33(&FB_FX_MAT33_AT(fx, 112), &FB_FX_MAT33_AT(fx, 112));
    }

    FB_LP_U32(fx, 296) = color_kind;
    FbFx_SetColorPreset(FB_ADD_BYTES(fx, 300), FB_LP_U32(fx, 296));
}
