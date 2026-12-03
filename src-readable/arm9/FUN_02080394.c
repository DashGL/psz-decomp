// FUN_02080394 - readable. matched: src/arm9/FUN_02080394.c
/* Sync an attached effect's position and orientation to its owner actor's bone, applying floor clamp, yaw sync, or local offset. */
#include "psz_game_v9.h"

void Effect_SyncToOwnerBone(G9BoneFollowEffect *fx)
{
    MtxFx43 bone_m43;
    MtxFx33 bone_m33;
    VecFx32 world_pos;
    G9BoneOwnerActor *owner = G9_AS_BONE_OWNER(G9Actor_FindById(G9_AS_U32(fx->owner_id)));
    void *owner_model;
    s32 bone_idx, is_special, attach_flags;
    if (!owner)
        return;
    owner_model = owner->model_obj;
    if (!owner_model)
        return;
    bone_idx = fx->bone_idx;
    is_special = 0;
    do {
        if (bone_idx < G9_SPECIAL_BONE_MIN)
            break;
        if (bone_idx > G9_SPECIAL_BONE_MAX)
            break;
        is_special = 1;
    } while (0);
    if (is_special) {
        G9Effect_UpdateSpecialBone(fx, owner_model);
        return;
    }
    if (!G9Model_GetBoneMatrix(owner_model, G9_AS_U32(G9_VOL_LOAD_S8(fx->bone_idx)), &bone_m43, &bone_m33))
        return;
    world_pos.x = bone_m43.m[3][0];
    world_pos.y = bone_m43.m[3][1];
    world_pos.z = bone_m43.m[3][2];
    attach_flags = fx->attach_flags;
    if (G9_NZ_BIT(attach_flags, G9_BONE_FX_FLAG_FLOOR_Y))
        world_pos.y = g_G9FloorClampY;
    if (G9_NZ_BIT(attach_flags, G9_BONE_FX_FLAG_COPY_ROT)) {
        s32 alt_bone = fx->alt_rot_bone;
        if (alt_bone != -1 && alt_bone != fx->bone_idx) {
            if (!G9Model_GetBoneMatrix(owner_model, G9_AS_U32(alt_bone), &bone_m43, &bone_m33))
                return;
        }
        fx->orient_mtx = bone_m33;
    } else {
        s32 owner_yaw = owner->facing_yaw;
        if (G9_NZ_BIT(attach_flags, G9_BONE_FX_FLAG_SYNC_YAW) && owner_yaw != fx->synced_yaw) {
            fx->synced_yaw = G9_AS_U16(owner_yaw);
            fx->yaw = G9_AS_U16(fx->base_yaw + fx->synced_yaw);
            G9Effect_RebuildMatrix(fx);
        }
        if (fx->use_local_offset) {
            s32 trig_idx = owner_yaw >> 4;
            s32 sin_val = g_G9TrigTable[trig_idx * 2];
            s32 off_z = fx->off_z;
            s32 cos_val = g_G9TrigTable[trig_idx * 2 + 1];
            s32 off_x = fx->off_x;
            world_pos.x += ((off_x * cos_val) >> FX32_SHIFT) + ((off_z * sin_val) >> FX32_SHIFT);
            world_pos.y += fx->off_y;
            world_pos.z += ((off_z * cos_val) >> FX32_SHIFT) - ((off_x * sin_val) >> FX32_SHIFT);
        }
    }
    fx->pos = world_pos;
}
