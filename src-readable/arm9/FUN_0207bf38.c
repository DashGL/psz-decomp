// FUN_0207bf38 - readable. matched: src/arm9/FUN_0207bf38.c
/* Construct a kind-21 chain technique effect and zero its hop state. */
#include <psz_menu_sys.h>

TechChain21 *TechChain21_Ctor(TechChain21 *chain)
{
    TechEffectBase_Ctor(chain);
    chain->base.vtable = g_TechChain21VtableInit;
    vec3_set(&chain->origin, 0, 0, 0);
    chain->step_a = 1;
    chain->step_b = 1;
    chain->state_a = 0;
    chain->state_b = 0;
    chain->state_c = 0;
    chain->yaw_a = 0;
    chain->yaw_b = 0;
    chain->val_a = 0;
    chain->val_b = 0;
    chain->val_c = 0;
    chain->max_hops = 0;
    chain->hop_count = 0;
    chain->sub_angle = 0;
    chain->tech_level = 0;
    chain->val_e = 0;
    chain->finished = 0;
    chain->val_f = 0;
    chain->target_id = TECH_EFFECT_NONE;
    chain->val_g = 0;
    return chain;
}
