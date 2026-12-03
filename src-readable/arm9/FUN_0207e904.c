// FUN_0207e904 - readable. matched: src/arm9/FUN_0207e904.c
//
// Initializes a spark/ring burst effect by copying descriptor parameters,
// clearing sub-effect slots, rolling lifetime duration, and loading mode-
// specific scale, step, radius, height, and burst count parameters.

#include "psz_arm9_final_c.h"

void SparkEffect_Setup(FcSparkEffect *fx, FcEffectBaseDesc *desc, int mode, int index)
{
    int slot_idx, scale_val;
    VecFx32 scale_vec;

    FC_EffectBaseInit(fx, desc, 0);
    fx->copy_h0 = desc->h0;
    fx->copy_h1 = desc->h1;
    fx->copy_sub5 = desc->sub5;
    fx->copy_w16 = desc->w16;
    fx->copy_w20 = desc->w20;
    fx->copy_w24 = desc->w24;
    fx->copy_w28 = desc->w28;
    fx->copy_pos = desc->pos;
    fx->copy_vel = desc->vel;
    fx->copy_rot0 = desc->rot0;
    fx->copy_rot1 = desc->rot1;
    fx->copy_rot2 = desc->rot2;
    fx->copy_rot3 = desc->rot3;
    fx->copy_w64 = desc->w64;
    fx->copy_w68 = desc->w68;
    fx->copy_w72 = desc->w72;
    fx->copy_w76 = desc->w76;
    fx->copy_w80 = desc->w80;
    fx->copy_effect_id = desc->w84;
    fx->copy_caster_id = desc->caster_id;
    fx->copy_w92 = desc->w92;
    fx->copy_power = desc->power_param;
    fx->mode = mode;
    for (slot_idx = 0; slot_idx < 9; slot_idx++)
        fx->slots[slot_idx] = 0;
    fx->burst_count = 0;
    fx->burst_flag = 0;
    fx->scale_param = 4096;
    fx->step_param = 0;
    fx->height_param = 0;
    {
        int frames = FC_RngNextMod(FC_RngStateUnk, 3) + 13;
        fx->total_ticks = frames * fx->tick_scale;
    }
    scale_val = 0;
    switch (fx->mode) {
    default:
    case 0:
        fx->scale_param = fx->scale_vec.x;
        fx->step_param = 1;
        scale_val = fx->scale_vec.x;
        fx->height_param = 0;
        fx->burst_count = 1;
        fx->burst_flag = 1;
        fx->copy_effect_id = 39;
        break;
    case 1:
        fx->burst_flag = 1;
        fx->copy_effect_id = 40;
        if (index >= 0 && index < 3) {
            fx->scale_param = (FC_SparkScaleTable[index] << 12) / 10;
            fx->step_param = (FC_SparkStepTable[index] << 12) / 10;
            scale_val = (FC_SparkRadiusTable[index] << 12) / 10;
            fx->height_param = FC_SparkHeightTable[index] << 12;
            fx->burst_count = FC_SparkCountTable[index];
        }
        break;
    }
    scale_vec.x = scale_val;
    scale_vec.y = scale_val;
    scale_vec.z = scale_val;
    fx->scale_vec = scale_vec;
}
