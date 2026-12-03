// FUN_0207acc8 - readable. matched: src/arm9/FUN_0207acc8.c
/* Advance an arcing technique projectile along its rotated Z-radius path, emit trail 31, and detonate into ground effect 39. */
#define G9_USE_ARM_MTX_FULL
#include "psz_game_v9.h"

s32 TechProj_StepArcFlight(G9ArcTechProj *proj)
{
    G9EffectSpawnDesc trail_fx, end_fx;
    MtxFx43 arc_mtx, rot_mtx;
    VecFx32 next_pos, ground_pos;
    s32 step_result = G9TechProj_StepBase(proj);
    if (!step_result && G9Effect_IsActive(proj) && proj->cur_step < proj->max_steps) {
        s32 arc_angle = G9_AS_U16(proj->ang_step * proj->cur_step);
        s32 trig_idx;
        MTX_Identity43_(&arc_mtx);
        MTX_TransApply43(&arc_mtx, &arc_mtx, 0, 0, -proj->arc_radius);
        MTX_Identity43_(&rot_mtx);
        trig_idx = (arc_angle >> 4) * 2;
        G9Mtx_RotX43(&rot_mtx, g_G9TrigTableUnk[trig_idx], g_G9TrigTableUnk[trig_idx + 1]);
        MTX_Concat43(&arc_mtx, &rot_mtx, &arc_mtx);
        arc_mtx.m[3][2] += proj->arc_radius;
        if (proj->max_z < arc_mtx.m[3][2])
            proj->max_z = arc_mtx.m[3][2];
        else
            arc_mtx.m[3][2] = proj->max_z;
        MTX_Identity43_(&rot_mtx);
        trig_idx = (proj->yaw >> 4) * 2;
        G9Mtx_RotY43(&rot_mtx, g_G9TrigTableUnk[trig_idx], g_G9TrigTableUnk[trig_idx + 1]);
        MTX_Concat43(&arc_mtx, &rot_mtx, &arc_mtx);
        vec3_set(&next_pos, arc_mtx.m[3][0] + proj->origin_x,
                 arc_mtx.m[3][1] + proj->origin_y, arc_mtx.m[3][2] + proj->origin_z);
        proj->pos = next_pos;
        proj->trail_timer++;
        if (proj->trail_timer > proj->trail_interval) {
            G9EffectParam_Init(&trail_fx);
            trail_fx.pos = proj->pos;
            trail_fx.effect_kind = G9_ARC_TRAIL_FX_KIND;
            trail_fx.owner_id = proj->owner_id;
            G9Effect_Spawn(&trail_fx, proj->tech_tier, 0);
            proj->trail_timer = 0;
        }
        proj->cur_step++;
        if (proj->cur_step >= proj->max_steps) {
            proj->flags |= G9_TECH_FLAG_ACTIVE;
            G9EffectParam_Init(&end_fx);
            ground_pos.x = proj->pos.x;
            ground_pos.y = 0;
            ground_pos.z = proj->pos.z;
            end_fx.pos = ground_pos;
            end_fx.effect_kind = G9_ARC_END_FX_KIND;
            end_fx.param_a = 3;
            end_fx.param_b = 3;
            end_fx.param_c = ~0u;
            G9GroundBurst_Spawn(&end_fx, 1, proj->tech_tier);
        }
    }
    return step_result;
}
