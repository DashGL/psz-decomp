// FUN_02043a90 - readable. matched: src/arm9/FUN_02043a90.c
/* Allocate and initialize an enemy's model part array, load part models, apply scale, and attach child parts. */
#define FB_SELF_02043A90
#include "psz_arm9_final_b.h"

void Enemy_InitModelParts(char *enemy)
{
    void *manager = g_FbPlayerMgrPtr;
    FbEnemyPartData *data = FB_LP_PTR(enemy, 20);
    int part_idx, ch_idx;
    FbVec3U32 scale_vec, offset_vec;

    FB_LP_U32(enemy, 156) = data->part_count;
    FB_LP_PTR(enemy, 152) = FbArray_NewWithCtor(FB_LP_U32(enemy, 156), 112, 0, FbModelPart_Ctor, 0);

    for (part_idx = 0; part_idx < FB_INT(FB_LP_U32(enemy, 156)); part_idx++) {
        FbPartSpec *spec = &data->specs[part_idx];
        FbModelPart *parts = FB_LP_PTR(enemy, 152);
        FbModelPart *part = &parts[part_idx];
        u32 model_id, scale_fx;
        void *handle;

        part->model = 0;
        part->attach_mode = 1;
        part->parent_part = 0;
        part->parent_node = 0;
        part->offset = FB_ZERO_VEC3_U32;
        FbMtx33_Identity(&part->custom_rot);
        part->rot_x = 0;
        part->rot_y = 0;
        part->rot_z = 0;
        part->part_flags = 0;
        for (ch_idx = 0; ch_idx < 5; ch_idx++) {
            part->channels[ch_idx].anim_id = 65535;
            part->channels[ch_idx].flags = 0;
            part->channels[ch_idx].speed = 4096;
        }

        model_id = FbAnimBank_LookupPart(g_FbAnimBankMgr, *((FbEnemyPartData *)FB_LP_PTR(enemy, 20))->header_bytes, spec->model_idx);
        if (spec->attach_mode == 2) {
            handle = FbResMgr_CreateAttachedModel(manager, model_id, 7, 65535);
            FbModel_AttachToParentNode(handle, ((FbModelPart *)FB_LP_PTR(enemy, 152))[spec->parent_part].model, spec->parent_node);
            part->model = handle;
        } else
            part->model = FbResMgr_CreateWorldModel(manager, model_id, 7, 65535);

        scale_fx = FB_PART_DATA_SCALE((FbEnemyPartData *)FB_LP_PTR(enemy, 20));
        if (scale_fx != 4096) {
            vec3_set(&scale_vec, scale_fx, scale_fx, scale_fx);
            FB_FX_VEC3_OFF(enemy, 76) = scale_vec;
            FbModel_SetScaleVec(part->model, FB_ADD_BYTES(enemy, 76));
        }

        switch (spec->attach_mode) {
        case 0:
            part->attach_mode = 0;
            vec3_set(&offset_vec, spec->offset_x, spec->offset_y, spec->offset_z);
            part->offset = offset_vec;
            part->rot_y = spec->yaw;
            break;
        case 1:
            part->attach_mode = 1;
            break;
        case 2:
            part->attach_mode = 2;
            part->parent_part = spec->parent_part;
            part->parent_node = spec->parent_node;
            break;
        }

        if (FB_ENUM_BOOL_NEZ(spec->flags & 2))
            part->part_flags |= 2;
        FbEnemy_SetPartVisible(enemy, part_idx, FB_NOT_ZERO(spec->flags & 1));
    }
}
