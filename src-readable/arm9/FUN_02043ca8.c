// FUN_02043ca8 - readable. matched: src/arm9/FUN_02043ca8.c
/* Update world positions and Euler/custom rotation matrices for all visible parts of an enemy model. */
#define FB_SELF_02043CA8
#include "psz_arm9_final_b.h"

void Enemy_UpdateModelTransforms(char *enemy)
{
    int part_idx;
    FbMat33U32 rot_out_a, rot_x_a, rot_y_a, rot_z_a;
    FbMat33U32 rot_out_b, rot_x_b, rot_y_b, rot_z_b;
    FbVec3U32 world_pos;

    if (FB_BIT_TEST_ZERO(FB_LP_U32(enemy, 148), 1))
        return;

    for (part_idx = 0; part_idx < FB_S32_AT(enemy, 156); part_idx++) {
        FbModelPart *part = &((FbModelPart *)FB_LP_PTR(enemy, 152))[part_idx];
        void *model_obj = part->model;

        if (FB_BIT_INV_NEZ(part->part_flags, 1))
            continue;

        switch (part->attach_mode) {
        case 1:
            vec3_set(&world_pos,
                FB_LP_U32(enemy, 56) + part->offset.x,
                FB_LP_U32(enemy, 60) + part->offset.y,
                FB_LP_U32(enemy, 64) + part->offset.z);
            FbModel_SetPosition(model_obj, &world_pos);
            if (!part->rot_x && !part->rot_z)
                FbModel_SetYaw(model_obj, FB_U16(FB_LP_U16(enemy, 68) + part->rot_y));
            else {
                FB_MAT33_ROT_AXIS(FbMtx33_RotX, rot_x_a, part->rot_x);
                FB_MAT33_ROT_AXIS(FbMtx33_RotY, rot_y_a, (part->rot_y + FB_LP_U16(enemy, 68)));
                FB_MAT33_ROT_AXIS(FbMtx33_RotZ, rot_z_a, part->rot_z);
                FbMtx33_Concat(&rot_z_a, &rot_x_a, &rot_out_a);
                FbMtx33_Concat(&rot_out_a, &rot_y_a, &rot_out_a);
                FB_MODEL_ROT_MTX(model_obj) = rot_out_a;
            }
            break;
        case 0:
            FbModel_SetPosition(model_obj, &part->offset);
            if (FB_BIT_TEST_BOOL(part->part_flags, 4))
                FB_MODEL_ROT_MTX(model_obj) = part->custom_rot;
            else if (!part->rot_x && !part->rot_z)
                FbModel_SetYaw(model_obj, part->rot_y);
            else {
                FB_MAT33_ROT_AXIS(FbMtx33_RotX, rot_x_b, part->rot_x);
                FB_MAT33_ROT_AXIS(FbMtx33_RotY, rot_y_b, part->rot_y);
                FB_MAT33_ROT_AXIS(FbMtx33_RotZ, rot_z_b, part->rot_z);
                FbMtx33_Concat(&rot_z_b, &rot_x_b, &rot_out_b);
                FbMtx33_Concat(&rot_out_b, &rot_y_b, &rot_out_b);
                FB_MODEL_ROT_MTX(model_obj) = rot_out_b;
            }
            break;
        case 2:
            break;
        }
    }
}
