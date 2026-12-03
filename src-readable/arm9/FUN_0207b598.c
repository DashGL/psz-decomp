// FUN_0207b598 - readable. matched: src/arm9/FUN_0207b598.c
//
// Initializes a Zonde lightning technique effect: computes bolt count, scale,
// timing jitter across lanes, and vertical target strike position from either
// locked target coordinates or caster facing direction.

#include "psz_arm9_final_c.h"

void ZondeEffect_Setup(FcZondeEffect *fx, void *desc, int level, int mode)
{
    VecFx32 position, base, mode_adj, if_adj, delta, else_adj, zero;
    FcProjSpec6 spec_copy, spec_raw;
    int scale, variation, spread, idx, height;
    s16 range, low;

    FC_EffectBaseInit(fx, desc, 0);
    fx->tech_level = level;
    fx->tier_index = (fx->tech_level - 1) / 5;
    fx->alt_mode = mode;
    FC_ProjGetTechSpec(&spec_raw, 2, fx->tech_level, 0);
    spec_copy = spec_raw;
    fx->seg_count = 6;
    fx->seg_height = 0x7fff / fx->seg_count;
    fx->bolt_width = 0x800;
    fx->bolt_radius = FC_AS_INT(spec_copy.bytes[2]) << 12;
    for (idx = 0; idx < 8; idx++)
        fx->lane_steps[idx] = 2;
    scale = 0x1000;
    variation = 0;
    spread = 0;
    if (fx->tier_index >= 0 && fx->tier_index < 3) {
        fx->bolt_count = FC_ZondeBoltCountTable[fx->tier_index];
        scale = (FC_ZondeScaleTable[fx->tier_index] << 12) / 10;
        variation = (FC_ZondeScaleVarTable[fx->tier_index] << 12) / 10;
        spread = FC_ZondeSpreadTable[fx->tier_index];
    }
    {
        int frames = FC_AS_INT(FC_RngNextMod(FC_RngStateUnk, 10)) + 14;
        fx->total_ticks = fx->warmup_ticks + frames * fx->tick_scale;
    }
    fx->lane_start[0] = fx->warmup_ticks;
    fx->lane_end[0] = fx->total_ticks;
    for (idx = 1; idx < fx->bolt_count; idx++) {
        int jitter = FC_AS_INT(FC_RngNextMod(FC_RngStateUnk, 0x5000));
        fx->lane_start[idx] = fx->warmup_ticks + jitter;
        fx->lane_end[idx] = fx->total_ticks - FC_AS_INT(FC_RngNextMod(FC_RngStateUnk, 0x5000));
    }
    fx->render_layer = 2;
    height = fx->seg_height * fx->seg_count;
    if (fx->alt_mode) {
        vec3_set(&mode_adj, fx->pos.x, height + fx->pos.y, fx->pos.z);
        fx->pos = mode_adj;
    } else {
        int handle = FC_PlayerGetTargetHandle(fx->caster_id, 0);
        int sub = FC_PlayerGetTargetSub(fx->caster_id, 0);
        int hit = 0;
        position.x = 0;
        position.y = 0;
        position.z = 0;
        if (handle != -1)
            hit = FC_TargetGetWorldPos(&position, handle, sub);
        if (hit) {
            delta.x = 0;
            delta.y = height;
            delta.z = 0;
            FC_Vec3Add(&if_adj, &position, &delta);
            fx->pos = if_adj;
            fx->target_handle = handle;
            fx->target_sub = sub;
        } else {
            FcActorYawPos *caster = FC_ActorFindById(fx->caster_id);
            int angle = 0;
            int rad, tbl_idx;
            FC_MemZero(&base, 12);
            if (caster) {
                angle = caster->yaw;
                FC_Vec3Assign(&base, &caster->pos);
            }
            rad = fx->bolt_radius;
            tbl_idx = (angle >> 4) * 2;
            else_adj.x = base.x + ((FC_SinCosTableUnk[tbl_idx] * rad) >> 12);
            else_adj.y = height;
            else_adj.z = base.z + ((FC_SinCosTableUnk[tbl_idx + 1] * rad) >> 12);
            fx->pos = else_adj;
        }
    }
    zero.x = 0;
    zero.y = 0;
    zero.z = 0;
    fx->scale_vec = zero;
    range = FC_AS_S16(spread * 2);
    low = FC_AS_S16(-spread);
    for (idx = 0; idx < 8; idx++) {
        if (idx == 0 || idx >= fx->bolt_count)
            fx->lane_tapers[idx] = 0;
        else
            fx->lane_tapers[idx] = low + FC_RngNextMod(FC_RngStateUnk, range);
    }
    fx->burst_scale = scale + FC_AS_INT(FC_RngNextMod(FC_RngStateUnk, variation));
}
