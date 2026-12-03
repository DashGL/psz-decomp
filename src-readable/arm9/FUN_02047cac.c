// FUN_02047cac - readable. matched: src/arm9/FUN_02047cac.c
/* Update a node-attached effect's world transform, applying bitmask-selected 90/180/270 axis rotations. */
#define FB_SELF_02047CAC
#include "psz_arm9_final_b.h"

void Effect_UpdateNodeBillboard(char *fx)
{
    char *owner;
    FbTransform43 node_xform;
    FbMat33U32 node_rot;
    FbVec3U32 world_pos, cached_pos, submit_pos;
    FbMat33U32 saved_rot;
    FbVec3U32 sampled_pos;
    FbMat33U32 rot0, out0, rot1, out1, rot2, out2, rot3, out3, rot4, out4;
    FbMat33U32 rot5, out5, rot6, out6, rot7, out7, rot8, out8, rot9, out9, rot10, out10;

    if (!fx || !FB_LP_U32(fx, 48))
        return;

    owner = FbEntity_LookupById(FB_LP_U32(fx, 232));
    if (owner && FB_S32_AT(fx, 72) >= 0) {
        FbModel_GetNodeTransform(FB_LP_PTR(owner, 140), 2, &node_xform, &node_rot);
        vec3_set(&sampled_pos, node_xform.w[9], node_xform.w[10], node_xform.w[11]);
        FB_FX_VEC3_OFF(fx, 92) = sampled_pos;
        world_pos.x = node_xform.w[9];
        world_pos.y = node_xform.w[10];
        world_pos.z = node_xform.w[11];
        FbG3d_SetTranslate(&world_pos);
        if (FB_LP_U32(fx, 268) & 1) {
            FbMtx33_Identity(&out0);
            FbMtx33_Identity(&rot0);
            FbMtx33_RotX(&rot0, g_FbTrigTable180[0], g_FbTrigTable180[1]);
            FbMtx33_Concat(&rot0, &FB_G3D_CUR_MTX33, &out0);
            FbG3d_ApplyMat33(&out0);
        }
        if (FB_LP_U32(fx, 268) & 8) {
            FbMtx33_Identity(&out1);
            FbMtx33_Identity(&rot1);
            FbMtx33_RotX(&rot1, g_FbTrigTable90[0], g_FbTrigTable90[1]);
            FbMtx33_Concat(&rot1, &FB_G3D_CUR_MTX33, &out1);
            FbG3d_ApplyMat33(&out1);
        }
        if (FB_LP_U32(fx, 268) & 16) {
            FbMtx33_Identity(&out2);
            FbMtx33_Identity(&rot2);
            FbMtx33_RotX(&rot2, g_FbTrigTableMisc[16], g_FbTrigTableMisc[17]);
            FbMtx33_Concat(&rot2, &FB_G3D_CUR_MTX33, &out2);
            FbG3d_ApplyMat33(&out2);
        }
        if (FB_LP_U32(fx, 268) & 32) {
            FbMtx33_Identity(&out3);
            FbMtx33_Identity(&rot3);
            FbMtx33_RotX(&rot3, g_FbTrigTable180[0], g_FbTrigTable180[1]);
            FbMtx33_Concat(&rot3, &FB_G3D_CUR_MTX33, &out3);
            FbG3d_ApplyMat33(&out3);
        }
        if (FB_LP_U32(fx, 268) & 64) {
            FbMtx33_Identity(&out4);
            FbMtx33_Identity(&rot4);
            FbMtx33_RotX(&rot4, g_FbTrigTable270[0], g_FbTrigTable270[1]);
            FbMtx33_Concat(&rot4, &FB_G3D_CUR_MTX33, &out4);
            FbG3d_ApplyMat33(&out4);
        }
        if (FB_LP_U32(fx, 268) & 128) {
            FbMtx33_Identity(&out5);
            FbMtx33_Identity(&rot5);
            FbMtx33_RotY(&rot5, g_FbTrigTable90[0], g_FbTrigTable90[1]);
            FbMtx33_Concat(&rot5, &FB_G3D_CUR_MTX33, &out5);
            FbG3d_ApplyMat33(&out5);
        }
        if (FB_LP_U32(fx, 268) & 256) {
            FbMtx33_Identity(&out6);
            FbMtx33_Identity(&rot6);
            FbMtx33_RotY(&rot6, g_FbTrigTable180[0], g_FbTrigTable180[1]);
            FbMtx33_Concat(&rot6, &FB_G3D_CUR_MTX33, &out6);
            FbG3d_ApplyMat33(&out6);
        }
        if (FB_LP_U32(fx, 268) & 512) {
            FbMtx33_Identity(&out7);
            FbMtx33_Identity(&rot7);
            FbMtx33_RotY(&rot7, g_FbTrigTable270[0], g_FbTrigTable270[1]);
            FbMtx33_Concat(&rot7, &FB_G3D_CUR_MTX33, &out7);
            FbG3d_ApplyMat33(&out7);
        }
        if (FB_LP_U32(fx, 268) & 1024) {
            FbMtx33_Identity(&out8);
            FbMtx33_Identity(&rot8);
            FbMtx33_RotZ(&rot8, g_FbTrigTable90[0], g_FbTrigTable90[1]);
            FbMtx33_Concat(&rot8, &FB_G3D_CUR_MTX33, &out8);
            FbG3d_ApplyMat33(&out8);
        }
        if (FB_LP_U32(fx, 268) & 2048) {
            FbMtx33_Identity(&out9);
            FbMtx33_Identity(&rot9);
            FbMtx33_RotZ(&rot9, g_FbTrigTable180[0], g_FbTrigTable180[1]);
            FbMtx33_Concat(&rot9, &FB_G3D_CUR_MTX33, &out9);
            FbG3d_ApplyMat33(&out9);
        }
        if (FB_LP_U32(fx, 268) & 4096) {
            FbMtx33_Identity(&out10);
            FbMtx33_Identity(&rot10);
            FbMtx33_RotZ(&rot10, g_FbTrigTable270[0], g_FbTrigTable270[1]);
            FbMtx33_Concat(&rot10, &FB_G3D_CUR_MTX33, &out10);
            FbG3d_ApplyMat33(&out10);
        }
        FB_FX_MAT33_AT(fx, 112) = FB_G3D_CUR_MTX33;
        FbG3d_FlushPosition();
    } else {
        cached_pos = FB_FX_VEC3_OFF(fx, 92);
        submit_pos.x = cached_pos.x;
        submit_pos.y = cached_pos.y;
        submit_pos.z = cached_pos.z;
        FbG3d_SetTranslate(&submit_pos);
        saved_rot = FB_FX_MAT33_AT(fx, 112);
        FbG3d_ApplyMat33(&saved_rot);
        FbG3d_FlushPosition();
    }
}
