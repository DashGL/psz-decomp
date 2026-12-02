// FUN_0207b4b4 - readable. matched: src/arm9/FUN_0207b4b4.c
/* Construct a kind-20 bolt effect and clear all eight bolt segment arrays. */
#include <psz_menu_sys.h>

TechBolt20 *TechBolt20_Ctor(TechBolt20 *bolt)
{
    s32 seg_idx;
    TechEffectBase_Ctor(bolt);
    bolt->base.vtable = g_TechBolt20Vtable;
    bolt->phase_a = 0;
    bolt->phase_b = 0;
    bolt->phase_c = 0;
    bolt->phase_d = 0;
    bolt->phase_e = 0;
    bolt->angle_a = 0;
    bolt->angle_b = 0;
    bolt->timer_a = 0;
    bolt->timer_b = 0;
    TechMem_ZeroArm(bolt->seg_x, TECH_BOLT_SEG_I32_BYTES);
    bolt->seg_count = 0;
    TechMem_ZeroArm(bolt->seg_rot, TECH_BOLT_SEG_I16_BYTES);
    TechMem_ZeroArm(bolt->seg_y, TECH_BOLT_SEG_I32_BYTES);
    TechMem_ZeroArm(bolt->seg_z, TECH_BOLT_SEG_I32_BYTES);
    bolt->tail_a = 0;
    bolt->tail_b = 0;
    bolt->tail_c = 0;
    bolt->target_id = TECH_EFFECT_NONE;
    bolt->tail_e = 0;
    for (seg_idx = 0; seg_idx < TECH_BOLT_SEG_COUNT; seg_idx++) {
        bolt->seg_x[seg_idx] = 0;
        bolt->seg_rot[seg_idx] = 0;
        bolt->seg_y[seg_idx] = 0;
        bolt->seg_z[seg_idx] = 0;
    }
    return bolt;
}
