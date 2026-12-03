// FUN_0207b26c - readable. matched: src/arm9/FUN_0207b26c.c
/* Initialize a type-1/5 technique bolt projectile, load tier/speed parameters, advance origin, and register collision. */
#define G9_USE_ARM_CRT_CLEAR
#include "psz_game_v9.h"

void TechProj_InitBoltA(G9TechProjActor *proj, G9TechParentInfo *parent, s32 init_val)
{
    VecFx32 col_mask, spawn_pos;
    G9TechParam6 param_copy;
    s32 col_args[2];
    G9TechProj_InitBase(proj, parent, init_val, 1, 5);
    {
        G9TechParam6 param_raw;
        s32 tier = proj->tech_tier;
        if (tier >= 0 && tier < G9_TECH_TIER_COUNT)
            proj->tier_param = g_G9TechTierTableA[tier];
        G9TechParam_Load(&param_raw, 1, proj->tech_level, 1);
        param_copy = param_raw;
    }
    proj->proj_speed = param_copy.bytes[3] << G9_TECH_SPEED_SHIFT;
    proj->end_frame = proj->base_frame + G9_TECH_LIFE_MULT * proj->frame_rate;
    proj->proj_mode = 2;
    G9TechProj_AdvanceOrigin(&spawn_pos, &proj->pos, proj->yaw);
    proj->pos = spawn_pos;
    if (G9Actor_IsLocalPlayer(G9_AS_U32(proj->owner_id))
        || G9Actor_IsAllyNpc(G9_AS_U32(proj->owner_id))
        || G9Actor_IsEnemy(proj->owner_id)) {
        col_mask = g_G9TechMaskTemplateA;
        if (G9Actor_IsEnemy(proj->owner_id)) {
            col_mask.x = 2;
            col_mask.y = 1;
            proj->attack_power = parent->damage_power;
        } else
            proj->attack_power = G9_TECH_DAMAGE_DEFAULT_A;
        crt_clear(G9_AS_U8_PTR(col_args), 8);
        col_args[1] = proj->owner_id;
        G9TechProj_ReleaseCol(proj);
        proj->col_handle = G9ColMgr_RegisterSensor(G9ColMgr_GetInstance(), proj->col_vol, 1, &col_mask, col_args);
        G9ColMgr_SetSensorLayer(G9ColMgr_GetInstance(), proj->col_handle, 0);
    }
    proj->flags |= G9_TECH_FLAG_ACTIVE;
}
