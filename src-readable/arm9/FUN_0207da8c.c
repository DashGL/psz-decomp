// FUN_0207da8c - readable. matched: src/arm9/FUN_0207da8c.c
//
// Initializes a randomized moving debris particle effect with tier-scaled
// initial velocity, spin angle, random duration, and inverse-lifetime
// deceleration vector.

#include "psz_arm9_final_c.h"

void DebrisEffect_Setup(FcDebrisEffect *fx, FcEffectBaseDesc *desc, int index, int variant)
{
    int scale, variation, count, fixed_val, inv_factor;
    u32 flt_bits;
    VecFx32 orig_vel, velocity, decel_vec;

    FC_EffectBaseInit(fx, desc, 0);
    scale = 4096;
    variation = 0;
    fx->spin_angle = 0;
    fx->variant = variant;
    if (index >= 0 && index < 3) {
        scale = (FC_DebrisScaleTable[index] << 12) / 10;
        variation = (FC_DebrisVarTable[index] << 12) / 10;
        if (!fx->variant)
            fx->spin_angle = FC_DebrisAng0Table[index];
        else
            fx->spin_angle = FC_DebrisAng1Table[index];
    }
    count = FC_RngNextMod(FC_RngStateUnk, 2) + 8;
    fx->total_ticks = count * fx->tick_scale;
    {
        int rnd_scale = FC_RngNextMod(FC_RngStateUnk, variation);
        orig_vel = desc->vel;
        scale += rnd_scale;
    }
    vec3_set(&velocity, FC_FX_MUL_ROUND(scale, orig_vel.x),
             FC_FX_MUL_ROUND(scale, orig_vel.y), FC_FX_MUL_ROUND(scale, orig_vel.z));
    fx->velocity = velocity;
    if (count > 0)
        flt_bits = FC_SoftFloatMul(0x3f000000, FC_SoftIntToFloat(count << 12));
    else
        flt_bits = FC_SoftFloatDiv(FC_SoftIntToFloat(count << 12), 0x3f000000);
    fixed_val = FC_SoftFloatToInt(flt_bits);
    FC_Fix12Inv(&inv_factor, &fixed_val);
    vec3_set(&decel_vec, FC_FX_MUL_ROUND(velocity.x, inv_factor),
             FC_FX_MUL_ROUND(velocity.y, inv_factor), FC_FX_MUL_ROUND(velocity.z, inv_factor));
    fx->decel = decel_vec;
    fx->elapsed = 0;
}
