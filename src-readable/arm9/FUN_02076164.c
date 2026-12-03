// FUN_02076164 - readable. matched: src/arm9/FUN_02076164.c
/* Compose an enemy attachment's world position and Z/X/Y rotation matrix from origin, root yaw, or bone transform. */
#include "psz_game_v9.h"

void Enemy_ComposeAttachTransform(G9AnchorEntity *entity, G9AttachTransformCfg *cfg, VecFx32 *out_pos, MtxFx33 *out_rot)
{
    VecFx32 world_pos;
    MtxFx33 rot_mtx;
    MtxFx43 bone_mtx;
    world_pos = g_G9ZeroVec3;
    MTX_Identity33_(&rot_mtx);
    {
        VecFx32 zero_vec, local_off;
        MtxFx33 rot_z, rot_x, rot_y;
        VecFx32 bone_copy;
        s32 angle, trig_idx, has_rot;
        switch (cfg->mode) {
        case G9_ATTACH_MODE_ORIGIN:
            break;
        case G9_ATTACH_MODE_ROOT_YAW:
            world_pos = entity->pos;
            angle = entity->yaw;
            trig_idx = (angle >> 4) * 2;
            G9Mtx_RotY33(&rot_mtx, g_G9TrigTable[trig_idx], g_G9TrigTable[trig_idx + 1]);
            break;
        case G9_ATTACH_MODE_BONE:
            if (G9Model_GetBoneMatrix(entity->model_slots[cfg->model_slot].model_obj,
                                      G9_AS_U32(cfg->bone_idx), &bone_mtx, &rot_mtx)) {
                crt_clear(G9_AS_U8_PTR(&zero_vec), sizeof(VecFx32));
                MTX_MultVec43(&zero_vec, &bone_mtx, &zero_vec);
                bone_copy.x = zero_vec.x;
                bone_copy.y = zero_vec.y;
                bone_copy.z = zero_vec.z;
                world_pos = bone_copy;
            }
            break;
        }
        vec3_set(&local_off, cfg->local_off.x, cfg->local_off.y, cfg->local_off.z);
        angle = cfg->rot_z;
        has_rot = !!angle;
        if (G9_NEZ(has_rot)) {
            trig_idx = (angle >> 4) * 2;
            G9Mtx_RotZ33(&rot_z, g_G9TrigTable[trig_idx], g_G9TrigTable[trig_idx + 1]);
            MTX_Concat33(&rot_mtx, &rot_z, &rot_mtx);
        }
        angle = cfg->rot_x;
        has_rot = !!angle;
        if (G9_NEZ(has_rot)) {
            trig_idx = (angle >> 4) * 2;
            MTX_RotX33_(&rot_x, g_G9TrigTable[trig_idx], g_G9TrigTable[trig_idx + 1]);
            MTX_Concat33(&rot_mtx, &rot_x, &rot_mtx);
        }
        angle = cfg->rot_y;
        has_rot = !!angle;
        if (G9_NEZ(has_rot)) {
            trig_idx = (angle >> 4) * 2;
            G9Mtx_RotY33(&rot_y, g_G9TrigTable[trig_idx], g_G9TrigTable[trig_idx + 1]);
            MTX_Concat33(&rot_mtx, &rot_y, &rot_mtx);
        }
        MTX_MultVec33(&local_off, &rot_mtx, &local_off);
        world_pos.x += local_off.x;
        world_pos.y += local_off.y;
        world_pos.z += local_off.z;
        *out_pos = world_pos;
        *out_rot = rot_mtx;
    }
}
