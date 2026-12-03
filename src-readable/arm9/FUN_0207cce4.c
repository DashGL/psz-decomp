// FUN_0207cce4 - readable. matched: src/arm9/FUN_0207cce4.c
/* Initialize a type-3/15 technique burst snapped to its owner's bone 2, registering collision and tier-scaled radius. */
#define G9_USE_ARM_CRT_CLEAR
#include "psz_game_v9.h"

void TechProj_InitBurstE(G9TechBurstActor *burst, G9TechParentInfo *parent, s32 init_val)
{
    MtxFx43 bone_m43;
    MtxFx33 bone_m33;
    VecFx32 bone_pos, col_mask, scale_vec, spawn_pos;
    G9TechProj_InitBase(burst, parent, init_val, 3, 15);
    {
        G9ScreenPair2D col_args;
        G9TechParam6 param_copy;
        burst->burst_flag = 1;
        {
            G9ScreenPair2D cyl_center;
            G9TechParam6 param_raw;
            s32 tier, scale_val;
            tier = burst->tech_tier;
            scale_val = FX32_ONE;
            if (tier >= 0 && tier < G9_TECH_TIER_COUNT)
                scale_val = g_G9TechScaleTableE[tier];
            scale_vec.x = scale_val;
            scale_vec.y = scale_val;
            scale_vec.z = scale_val;
            burst->scale = scale_vec;
            G9TechProj_AdvanceOrigin(&spawn_pos, &burst->pos, burst->yaw);
            burst->pos = spawn_pos;
            if (G9Actor_IsPlayerOrNpc(burst->owner_id)) {
                G9EntityModelOwner *owner = G9_AS_ENTITY_MODEL_OWNER(G9Actor_GetEntityById(G9_AS_U32(burst->owner_id)));
                if (owner) {
                    void *owner_model = owner->model_obj;
                    if (owner_model) {
                        G9Model_GetBoneMatrix(owner_model, G9_TECH_OWNER_BONE_ID, &bone_m43, &bone_m33);
                        vec3_set(&bone_pos, bone_m43.m[3][0], bone_m43.m[3][1], bone_m43.m[3][2]);
                        burst->pos = bone_pos;
                    }
                }
            }
            if (G9Actor_IsLocalPlayer(G9_AS_U32(burst->owner_id))
                || G9Actor_IsAllyNpc(G9_AS_U32(burst->owner_id))
                || G9Actor_IsEnemy(burst->owner_id)) {
                col_mask = g_G9TechMaskTemplateE;
                if (G9Actor_IsEnemy(burst->owner_id)) {
                    col_mask.x = 2;
                    col_mask.y = 1;
                    burst->attack_power = parent->damage_power;
                } else
                    burst->attack_power = G9_TECH_DAMAGE_DEFAULT_E;
                crt_clear(G9_AS_U8_PTR(&col_args), 8);
                col_args.y = burst->owner_id;
                G9TechProj_ReleaseCol(burst);
                burst->col_handle = G9ColMgr_RegisterSensor(G9ColMgr_GetInstance(), burst->col_vol, 1, &col_mask, &col_args);
                G9ColMgr_SetSensorLayer(G9ColMgr_GetInstance(), burst->col_handle, 0);
            }
            G9TechParam_Load(&param_raw, 3, burst->tech_level, 1);
            param_copy = param_raw;
            cyl_center.x = burst->pos.x;
            cyl_center.y = burst->pos.z;
            G9ColCyl_Init(burst->cyl_shape, &cyl_center, param_copy.bytes[2] << FX32_SHIFT);
        }
    }
}
