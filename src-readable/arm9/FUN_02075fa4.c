// FUN_02075fa4 - readable. matched: src/arm9/FUN_02075fa4.c
//
// Computes a hitbox slot's world-space XZ center and yaw from either the
// owner's root transform or an attached model node matrix, applying any
// rotated local XZ offset.

#include "psz_arm9_final_c.h"

void Hitbox_UpdateTransform(FcHitboxOwner *owner, FcHitboxCfg *config, FcHitboxSlotRef *entry)
{
    MtxFx43 matrix;
    MtxFx33 rotation;
    VecFx32 origin_vec, forward_vec, dir_vec, cross_vec;
    int pos_x = 0, pos_z = 0, angle = 0;
    FcHitboxCfgData *data = config->data;
    int off_x, off_z, sin_val, cos_val;

    switch (data->attach_mode) {
    case 0:
        break;
    case 1:
        pos_x = owner->pos_x;
        pos_z = owner->pos_z;
        angle = owner->yaw;
        break;
    case 2:
        FC_ModelPartGetMatrixMtx(owner->models[data->model_idx].part_ptr, data->node_idx, &matrix, &rotation);
        FC_MemZero(&origin_vec, 12);
        FC_Vec3TransformMat43(&origin_vec, &matrix, &origin_vec);
        pos_x = origin_vec.x;
        pos_z = origin_vec.z;
        forward_vec = FC_UnitForwardZ;
        FC_Vec3TransformMat33(&forward_vec, &rotation, &dir_vec);
        dir_vec.y = 0;
        if (!dir_vec.x && !dir_vec.z) {
            dir_vec.x = forward_vec.x;
            dir_vec.y = forward_vec.y;
            dir_vec.z = forward_vec.z;
        }
        FC_Vec3Normalize(&dir_vec, &dir_vec);
        angle = FC_AcosFx(dir_vec.z);
        FC_Vec3Cross(&forward_vec, &dir_vec, &cross_vec);
        if (cross_vec.y < 0)
            angle = FC_AS_U16(65536 - angle);
        break;
    }
    off_x = data->offset_x;
    off_z = data->offset_z;
    if (angle && (off_x || off_z)) {
        long long sin_l, cos_l, dx_l, dz_l;
        sin_val = FC_SinCosTable[(angle >> 4) * 2];
        cos_val = FC_SinCosTable[(angle >> 4) * 2 + 1];
        sin_l = sin_val;
        dz_l = off_z;
        cos_l = cos_val;
        dx_l = off_x;
        off_x = FC_AS_INT((dx_l * cos_l + 2048) >> 12) + FC_AS_INT((dz_l * sin_l + 2048) >> 12);
        off_z = FC_AS_INT((dz_l * cos_l + 2048) >> 12) - FC_AS_INT((dx_l * sin_l + 2048) >> 12);
    }
    FC_HitboxSetCenter(owner, entry->slot_id, pos_x + off_x, pos_z + off_z);
    FC_HitboxSetAngle(owner, entry->slot_id, angle);
}
