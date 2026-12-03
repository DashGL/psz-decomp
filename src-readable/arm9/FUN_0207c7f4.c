// FUN_0207c7f4 - readable. matched: src/arm9/FUN_0207c7f4.c
//
// Sets up a Grants light-technique attack: scales visuals by tier, positions
// the strike on the player's locked target or forward range, spawns the child
// ring effect with callback, and assigns caster damage parameters.

#include "psz_arm9_final_c.h"

void GrantsProj_Setup(FcTechProjObj *proj, FcEffectBaseDesc *desc, int level)
{
    FcTechEffectDesc fx_desc;
    VecFx32 position, base, scale_vec, adjusted, added, delta, offset;
    FcProjSpec6 spec_copy, spec_raw;
    int scale, vscale, idx, handle;
    u32 sub;

    FC_ProjBaseInit(proj, desc, level, 3, 14);
    proj->active_flag = 1;
    scale = 4096;
    vscale = 4096;
    idx = proj->tier_index;
    if (idx >= 0 && idx < 3) {
        scale = FC_GrantsScaleTable[idx];
        vscale = FC_GrantsVScaleTable[idx];
    }
    scale_vec.x = vscale;
    scale_vec.y = vscale;
    scale_vec.z = vscale;
    proj->scale_vec = scale_vec;

    if (FC_ActorIdIsPlayer(proj->caster_id)) {
        int found;
        FC_ProjOffsetStartPos(&adjusted, &proj->pos, proj->rot_y);
        proj->pos = adjusted;
        handle = FC_PlayerGetTargetHandle(proj->caster_id, 0);
        sub = FC_PlayerGetTargetSub(proj->caster_id, 0);
        position.x = 0;
        position.y = 0;
        position.z = 0;
        found = 0;
        if (handle != -1)
            found = FC_TargetGetWorldPos(&position, handle, sub);
        if (found) {
            delta.x = 0;
            delta.y = 4096;
            delta.z = 0;
            FC_Vec3Add(&added, &position, &delta);
            proj->pos = added;
            proj->target_handle = handle;
            proj->target_sub = sub;
        } else {
            FcActorYawPos *caster = FC_ActorFindById(proj->caster_id);
            int angle = 0;
            int distance;
            FC_MemZero(&base, 12);
            if (caster) {
                angle = caster->yaw;
                FC_Vec3Assign(&base, &caster->pos);
            }
            FC_ProjGetTechSpec(&spec_raw, 3, proj->tech_level, 0);
            spec_copy = spec_raw;
            distance = FC_AS_INT(spec_copy.bytes[2]) << 12;
            idx = (angle >> 4) * 2;
            offset.x = base.x + ((FC_SinCosTableDat[idx] * distance) >> 12);
            offset.y = 4096;
            offset.z = base.z + ((FC_SinCosTableDat[idx + 1] * distance) >> 12);
            proj->pos = offset;
        }
    }

    proj->effect_flags |= 1;
    FC_EffectSetPhase(proj, 5);
    FC_EffectDescInit(&fx_desc);
    fx_desc.f.pos = proj->pos;
    fx_desc.f.scale_val = scale;
    fx_desc.f.delay_frames = FC_DivS32Helper(proj->warmup_ticks, proj->tick_scale);
    fx_desc.f.caster_id = desc->caster_id;
    fx_desc.f.effect_id = 22;
    FC_EffectDescLoadRes(&fx_desc, 22);
    FC_EffectDescSetKind(&fx_desc, fx_desc.f.effect_id);
    proj->child_fx = FC_EffectSpawnChild(&fx_desc, 0);
    if (proj->child_fx)
        FC_EffectAttachCb(proj->child_fx, FC_GrantsChildCb, proj, 0);
    if (FC_ActorIdIsEnemy(proj->caster_id))
        proj->damage_param = desc->power_param;
    else
        proj->damage_param = 25;
}
