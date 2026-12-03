// FUN_0207d10c - readable. matched: src/arm9/FUN_0207d10c.c
/* Step a piercing/exploding technique projectile: update collider, spawn trail 31, and detonate AoE splash on hit stop. */
#include "psz_game_v9.h"

s32 TechProj_StepPierceAndBurst(G9PierceTechProj *proj)
{
    G9EffectSpawnDesc trail_fx;
    G9ImpactQuery13 hit_query, burst_query;
    G9ScreenPair2D cyl_xz;
    s32 step_result = G9TechProj_StepBase(proj);
    s32 stopped = 0, splash_rad;
    if (!step_result && G9Effect_IsActive(proj)) {
        if (proj->col_handle != -1) {
            cyl_xz.x = proj->pos.x;
            cyl_xz.y = proj->pos.z;
            G9ColCyl_Init(proj->cyl_shape, &cyl_xz, proj->col_radius);
            G9ColMgr_UpdateShape(G9ColMgr_GetInstance(), G9_AS_U32(proj->col_handle), 0, proj->cyl_shape);
            G9HitQuery_Init(&hit_query);
            hit_query.words[0] = proj->owner_id;
            hit_query.words[1] = proj->col_handle;
            hit_query.words[2] = proj->pos.y;
            hit_query.words[3] = proj->attack_power;
            hit_query.words[4] = G9_AS_S32(proj->flags);
            hit_query.words[5] = G9_PIERCE_HIT_PARAM_A;
            hit_query.words[6] = G9_PIERCE_HIT_PARAM_B;
            hit_query.words[7] = 1;
            hit_query.words[12] = 1;
            if (G9HitQuery_Execute(&hit_query) && (proj->flags & G9_PROJ_FLAG_STOP_ON_HIT))
                stopped = 1;
        }
        if (!stopped) {
            proj->trail_timer++;
            if (proj->trail_timer > proj->trail_interval) {
                G9EffectParam_Init(&trail_fx);
                trail_fx.pos = proj->pos;
                trail_fx.effect_kind = G9_ARC_TRAIL_FX_KIND;
                trail_fx.owner_id = G9_AS_U32(proj->owner_id);
                G9Effect_Spawn(&trail_fx, proj->tech_tier, 1);
                proj->trail_timer = 0;
            }
        }
    }
    if (stopped) {
        G9TechProj_ReleaseCol(proj);
        proj->flags |= G9_TECH_FLAG_STOPPED;
        proj->flags &= ~G9_TECH_FLAG_ACTIVE;
        G9Effect_SetState(proj, 5);
        proj->move_speed = 0;
        proj->base_frame = -1;
        proj->end_frame = -1;
        if (G9Actor_IsLocalPlayer(G9_AS_U32(proj->owner_id))
            || G9Actor_IsAllyNpc(G9_AS_U32(proj->owner_id))
            || G9Actor_IsEnemy(proj->owner_id)) {
            splash_rad = g_G9SplashRadiusTbl[proj->tech_tier];
            G9HitQuery_Init(&burst_query);
            burst_query.words[0] = proj->owner_id;
            burst_query.words[3] = proj->attack_power;
            burst_query.words[5] = G9_PIERCE_HIT_PARAM_A;
            burst_query.words[6] = G9_PIERCE_HIT_PARAM_B;
            G9Impact_SpawnAoE(G9_PIERCE_SPLASH_KIND, &burst_query, &proj->pos, splash_rad);
        }
    }
    return step_result;
}
