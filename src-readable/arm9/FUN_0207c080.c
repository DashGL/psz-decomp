// FUN_0207c080 - readable. matched: src/arm9/FUN_0207c080.c
//
// Initializes a Gizonde chain-lightning bolt: computes chain count, target
// endpoint (from target lock or caster forward reach), horizontal yaw, and
// segment step spacing along the bolt length.

#include "psz_arm9_final_c.h"

void GizondeEffect_Setup(FcGizondeEffect *fx, void *desc, int level, int slot)
{
    VecFx32 position, base, origin, if_adj, delta, else_adj, zero;
    FcProjSpec6 spec_copy, spec_raw;
    int duration, idx, hit, dx, dz;

    FC_EffectBaseInit(fx, desc, 0);
    fx->tech_level = level;
    fx->tier_index = (fx->tech_level - 1) / 5;
    FC_ProjGetTechSpec(&spec_raw, 2, fx->tech_level, 1);
    spec_copy = spec_raw;
    duration = (fx->tick_scale * spec_copy.bytes[2]) / (FC_AS_INT(spec_copy.bytes[3]) << 7);
    fx->scale_x = 2;
    fx->scale_z = 10;
    fx->seg_count = 6;
    fx->seg_step = 0x7fff / (fx->seg_count * fx->scale_z);
    fx->bolt_width = 0x800;
    fx->reach_radius = FC_AS_INT(spec_copy.bytes[2]) << 12;
    fx->draw_steps = 2;
    fx->slot_index = slot;
    idx = fx->tier_index;
    if (idx >= 0 && idx < 3)
        fx->chain_count = FC_GizondeChainTable[idx];
    {
        int jitter = FC_AS_INT(FC_RngNextMod(FC_RngStateUnk, 10));
        int frames = duration + jitter;
        fx->total_ticks = fx->warmup_ticks + frames * fx->tick_scale;
    }
    fx->mid_ticks = fx->warmup_ticks + (fx->total_ticks - fx->warmup_ticks) / 2;
    fx->render_layer = 2;
    origin.x = fx->pos.x;
    origin.y = 0x1000;
    origin.z = fx->pos.z;
    fx->origin = origin;
    fx->target_handle = FC_PlayerGetTargetHandle(fx->caster_id, fx->slot_index);
    fx->target_sub = FC_PlayerGetTargetSub(fx->caster_id, fx->slot_index);
    position.x = 0;
    position.y = 0;
    position.z = 0;
    hit = 0;
    if (fx->target_handle != -1)
        hit = FC_TargetGetWorldPos(&position, fx->target_handle, fx->target_sub);
    if (hit) {
        delta.x = 0;
        delta.y = 0x1000;
        delta.z = 0;
        FC_Vec3Add(&if_adj, &position, &delta);
        fx->pos = if_adj;
    } else {
        FcActorYawPos *caster = FC_ActorFindById(fx->caster_id);
        int angle = 0;
        int rad;
        FC_MemZero(&base, 12);
        if (caster) {
            angle = caster->yaw;
            FC_Vec3Assign(&base, &caster->pos);
        }
        rad = fx->reach_radius;
        idx = (angle >> 4) * 2;
        else_adj.x = base.x + ((FC_SinCosTableUnk[idx] * rad) >> 12);
        else_adj.y = 0x1000;
        else_adj.z = base.z + ((FC_SinCosTableUnk[idx + 1] * rad) >> 12);
        fx->pos = else_adj;
        fx->chain_count = 1;
        if (fx->slot_index > 0)
            fx->pos = fx->origin;
    }
    zero.x = 0;
    zero.y = 0;
    zero.z = 0;
    fx->scale_vec = zero;
    dx = -(fx->pos.x - fx->origin.x);
    dz = fx->pos.z - fx->origin.z;
    fx->bolt_yaw = FC_Atan2Fx(-dx, dz);
    fx->seg_step = FX_Sqrt(FC_FX_MUL_ROUND(dx, dx) + FC_FX_MUL_ROUND(dz, dz)) / (fx->seg_count * fx->scale_z);
}
