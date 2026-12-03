// FUN_0207d39c - readable. matched: src/arm9/FUN_0207d39c.c
//
// Sets up a Megid dark-technique projectile: scales by tier, places the
// strike at the locked target or forward reach, registers its collision
// hitbox for player/ally/enemy casters, and configures hit SFX metadata.

#include "psz_arm9_final_c.h"

void MegidProj_Setup(FcTechProjObj *proj, FcEffectBaseDesc *desc, int level)
{
    VecFx32 point, actor_pos, hit_op, scale_vec, rot_pos, sum_pos, offset_pos, placed_pos;
    FcProjSpec6 spec_copy;
    int col_args[2];
    FcProjSpec6 spec_raw;
    int tier_idx = 0, scale_val, handle, sub, got_target;
    u16 angle;
    FcActorYawPos *caster;

    FC_ProjBaseInit(proj, desc, level, 4, 18);
    proj->active_flag = 1;
    tier_idx = proj->tier_index;
    scale_val = 4096;
    if (tier_idx >= 0 && tier_idx < 3)
        scale_val = FC_MegidScaleTable[tier_idx];
    scale_vec.x = scale_val;
    scale_vec.y = scale_val;
    scale_vec.z = scale_val;
    proj->scale_vec = scale_vec;
    FC_ProjOffsetStartPos(&rot_pos, &proj->pos, proj->rot_y);
    proj->pos = rot_pos;
    handle = FC_PlayerGetTargetHandle(proj->caster_id, 0);
    sub = FC_PlayerGetTargetSub(proj->caster_id, 0);
    point.x = 0;
    point.y = 0;
    point.z = 0;
    got_target = 0;
    if (handle != -1)
        got_target = FC_TargetGetWorldPos(&point, handle, sub);
    if (got_target) {
        offset_pos.x = 0;
        offset_pos.y = 4096;
        offset_pos.z = 0;
        FC_Vec3Add(&sum_pos, &point, &offset_pos);
        proj->pos = sum_pos;
    } else {
        int dist;
        caster = FC_ActorFindById(proj->caster_id);
        angle = 0;
        FC_MemZero(&actor_pos, 12);
        if (caster) {
            angle = caster->yaw;
            FC_Vec3Assign(&actor_pos, &caster->pos);
        }
        FC_ProjGetTechSpec(&spec_raw, 4, proj->tech_level, 1);
        spec_copy = spec_raw;
        dist = spec_copy.bytes[2] << 12;
        placed_pos.x = actor_pos.x + ((dist * FC_SinCosTableDat[(FC_AS_INT(angle) >> 4) * 2]) >> 12);
        placed_pos.y = 4096;
        placed_pos.z = actor_pos.z + ((dist * FC_SinCosTableDat[(FC_AS_INT(angle) >> 4) * 2 + 1]) >> 12);
        proj->pos = placed_pos;
    }
    if (FC_ActorIdIsLocalPlayer(proj->caster_id) || FC_ActorIdIsNpcAlly(proj->caster_id) ||
        FC_ActorIdIsEnemy(proj->caster_id)) {
        hit_op = FC_MegidHitOpDefault;
        if (FC_ActorIdIsEnemy(proj->caster_id)) {
            hit_op.x = 2;
            hit_op.y = 1;
            proj->damage_param = desc->power_param;
        } else
            proj->damage_param = 28;
        FC_MemZero(col_args, 8);
        col_args[1] = proj->caster_id;
        FC_ProjBuildColShape(proj);
        proj->col_handle = FC_ColMgrRegister(FC_ColMgrGetInstance(), proj->col_desc, 1, &hit_op, col_args);
        FC_ColMgrSetGroup(FC_ColMgrGetInstance(), proj->col_handle, 0);
    }
    proj->sfx_group = 3;
    proj->sfx_id = 18;
    proj->sfx_slot = -1;
}
