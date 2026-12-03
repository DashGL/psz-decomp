// FUN_0207aa84 - readable. matched: src/arm9/FUN_0207aa84.c
//
// Sets up an arcing projectile attack's radius, flight duration, pitch step,
// and landing ground marker based on caster target distance or supplied range.

#include "psz_arm9_final_c.h"

void ArcProjectile_Setup(FcProjAttack *proj, FcProjCaster *caster, int level, int supplied_dist)
{
    VecFx32 target_pos, diff_vec;
    MtxFx43 translate_mtx, rotate_mtx;
    VecFx32 dest_pos;
    int hit_desc[13];
    VecFx32 shifted_pos;
    FcProjSpec6 spec_copy, spec_raw;
    int tier_idx = 0, radius, target_handle, target_sub, got_target;

    FC_ProjBaseInit(proj, caster, level, 0, 1);
    tier_idx = proj->tier_index;
    if (tier_idx >= 0 && tier_idx < 3)
        proj->fx_param = FC_ProjFxParamTable[tier_idx];
    FC_ProjOffsetStartPos(&shifted_pos, &proj->pos, proj->yaw);
    proj->pos = shifted_pos;
    proj->origin = proj->pos;

    FC_ProjGetTechSpec(&spec_raw, 0, proj->tech_level, 1);
    spec_copy = spec_raw;
    radius = (FC_AS_INT(spec_copy.bytes[2]) << 12) / 2;

    if (FC_ActorIdIsPlayer(proj->caster_id)) {
        target_handle = FC_PlayerGetTargetHandle(proj->caster_id, 0);
        target_sub = FC_PlayerGetTargetSub(proj->caster_id, 0);
        target_pos.x = 0;
        target_pos.y = 0;
        target_pos.z = 0;
        got_target = 0;
        if (target_handle != -1)
            got_target = FC_TargetGetWorldPos(&target_pos, target_handle, target_sub);
        if (got_target) {
            FC_Vec3Sub(&diff_vec, &proj->pos, &target_pos);
            diff_vec.y = 0;
            radius = FC_Vec3Length(&diff_vec) / 2;
        }
    } else if (supplied_dist)
        radius = supplied_dist / 2;

    proj->arc_radius = radius;
    proj->flight_steps = proj->arc_radius / (FC_AS_INT(spec_copy.bytes[3]) << 7);
    proj->total_ticks = (proj->flight_steps + 20) * proj->tick_scale + (proj->warmup_ticks << 1);
    proj->pitch_step = FC_AS_U16(98304 - FC_Atan2Fx(-proj->arc_radius, proj->arc_radius)) / proj->flight_steps;

    if (FC_ActorIdIsLocalPlayer(proj->caster_id) || FC_ActorIdIsNpcAlly(proj->caster_id) ||
        FC_ActorIdIsEnemy(proj->caster_id)) {
        if (FC_ActorIdIsEnemy(proj->caster_id))
            proj->damage_param = caster->power_param;
        else
            proj->damage_param = 20;
        FC_Mat43Identity(&translate_mtx);
        FC_Mat43Translate(&translate_mtx, &translate_mtx, 0, 0, proj->arc_radius << 1);
        FC_Mat43Identity(&rotate_mtx);
        tier_idx = (FC_AS_INT(proj->yaw) >> 4) * 2;
        FC_Mat43RotY(&rotate_mtx, FC_SinCosTableUnk[tier_idx], FC_SinCosTableUnk[tier_idx + 1]);
        FC_Mat43Concat(&translate_mtx, &rotate_mtx, &translate_mtx);
        {
            int dest_z = translate_mtx.m[3][2] + proj->origin.z;
            dest_pos.x = translate_mtx.m[3][0] + proj->origin.x;
            dest_pos.y = 0;
            dest_pos.z = dest_z;
        }
        tier_idx = proj->tier_index;
        if (tier_idx >= 0 && tier_idx < 3) {
            FC_HitDescInit(hit_desc);
            hit_desc[0] = proj->caster_id;
            hit_desc[3] = proj->damage_param;
            hit_desc[5] = 3;
            hit_desc[6] = 9;
            FC_GroundMarkerSpawn(proj->warmup_ticks / proj->tick_scale + proj->flight_steps,
                                 hit_desc, &dest_pos, FC_ProjMarkerFxTable[tier_idx]);
        }
    }
}
