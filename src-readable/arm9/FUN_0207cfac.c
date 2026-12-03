// FUN_0207cfac - readable. matched: src/arm9/FUN_0207cfac.c
/* Initialize a type-4/17 technique bolt projectile, compute speed/lifetime, set confused-enemy mask, and register collision. */
#define G9_USE_ARM_CRT_CLEAR
#include "psz_game_v9.h"

void TechProj_InitBoltB(G9TechProjActor *proj, G9TechParentInfo *parent, s32 init_val)
{
    VecFx32 col_mask, spawn_pos;
    G9TechParam6 param_copy;
    s32 col_args[2];
    G9TechProj_InitBase(proj, parent, init_val, 4, 17);
    {
        G9TechParam6 param_raw;
        s32 frame_rate, tier;
        G9TechParam_Load(&param_raw, 4, proj->tech_level, 0);
        param_copy = param_raw;
        proj->move_speed = param_copy.bytes[3] << G9_TECH_SPEED_SHIFT;
        frame_rate = proj->frame_rate;
        proj->end_frame = proj->base_frame + ((frame_rate * param_copy.bytes[2]) / proj->move_speed) * frame_rate;
        tier = proj->tech_tier;
        if (tier >= 0 && tier < G9_TECH_TIER_COUNT)
            proj->tier_param = g_G9TechTierTableB[tier];
    }
    G9TechProj_AdvanceOrigin(&spawn_pos, &proj->pos, proj->yaw);
    proj->pos = spawn_pos;
    col_mask = g_G9TechMaskTemplateB;
    if (G9Actor_IsEnemy(proj->owner_id)) {
        G9TargetEnemyObj *enemy;
        col_mask.x = 2;
        col_mask.y = 1;
        proj->attack_power = parent->damage_power;
        enemy = G9_AS_TARGET_ENEMY(G9EnemyHandle_Deref(G9EnemyMgr_LookupHandle(g_G9EnemyMgrPtr, G9_AS_U32(proj->owner_id))));
        if (enemy) {
            if (enemy->resist_ctx && G9EnemyResist_GetBase(enemy->resist_ctx) == G9_STATUS_CONFUSED)
                col_mask.y = 3;
        }
    } else
        proj->attack_power = G9_TECH_DAMAGE_DEFAULT_B;
    crt_clear(G9_AS_U8_PTR(col_args), 8);
    col_args[1] = proj->owner_id;
    G9TechProj_ReleaseCol(proj);
    proj->col_handle = G9ColMgr_RegisterSensor(G9ColMgr_GetInstance(), proj->col_vol, 1, &col_mask, col_args);
    G9ColMgr_SetSensorLayer(G9ColMgr_GetInstance(), proj->col_handle, 0);
    proj->flags |= G9_TECH_FLAG_ACTIVE;
    G9Effect_SetMode(proj, 5);
    proj->flags &= ~G9_TECH_FLAG_STOPPED;
}
