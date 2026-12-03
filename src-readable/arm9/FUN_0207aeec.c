// FUN_0207aeec - readable. matched: src/arm9/FUN_0207aeec.c
/* Initialize a ground-skimming type-1/4 technique bolt, flatten Y to zero, load tier/speed params, and register collision. */
#define G9_USE_ARM_CRT_CLEAR
#include "psz_game_v9.h"

void TechProj_InitGroundBolt(G9TechProjActor *proj, G9TechParentInfo *parent, s32 init_val)
{
    VecFx32 col_mask, projected, flat_pos;
    G9TechParam6 param_copy;
    s32 col_args[2];
    G9TechProj_InitBase(proj, parent, init_val, 1, 4);
    {
        G9TechParam6 param_raw;
        s32 tier = proj->tech_tier;
        if (tier >= 0 && tier < G9_TECH_TIER_COUNT)
            proj->tier_param = g_G9TechTierTableD[tier];
        G9TechParam_Load(&param_raw, 1, proj->tech_level, 0);
        param_copy = param_raw;
    }
    proj->move_speed = param_copy.bytes[3] << G9_TECH_SPEED_SHIFT;
    proj->end_frame = proj->base_frame + ((proj->frame_rate * param_copy.bytes[2]) / proj->move_speed) * proj->frame_rate;
    G9TechProj_AdvanceOrigin(&projected, &proj->pos, proj->yaw);
    proj->pos = projected;
    flat_pos.x = proj->pos.x;
    flat_pos.y = 0;
    flat_pos.z = proj->pos.z;
    proj->pos = flat_pos;
    if (G9Actor_IsLocalPlayer(G9_AS_U32(proj->owner_id))
        || G9Actor_IsAllyNpc(G9_AS_U32(proj->owner_id))
        || G9Actor_IsEnemy(proj->owner_id)) {
        col_mask = g_G9TechMaskTemplateD;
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
            proj->attack_power = G9_TECH_DAMAGE_DEFAULT_D;
        crt_clear(G9_AS_U8_PTR(col_args), 8);
        col_args[1] = proj->owner_id;
        G9TechProj_ReleaseCol(proj);
        proj->col_handle = G9ColMgr_RegisterSensor(G9ColMgr_GetInstance(), proj->col_vol, 1, &col_mask, col_args);
        G9ColMgr_SetSensorLayer(G9ColMgr_GetInstance(), proj->col_handle, 0);
    }
    proj->flags |= G9_TECH_FLAG_ACTIVE;
}
