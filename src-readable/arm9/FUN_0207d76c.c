// FUN_0207d76c - readable. matched: src/arm9/FUN_0207d76c.c
/* Allocate, construct, and initialize a kind-29/30 aura effect. */
#include <psz_menu_sys.h>

TechAura29 *TechAura29_Create(TechEffectRequest * req_arg, u32 level_arg)
{
    TechAura29 *effect = psz_new(TECH_AURA29_ALLOC_SIZE);
    if (effect)
        effect = TechAura29_Ctor(effect);
    if (effect)
        TechAura29_Init(effect, req_arg, level_arg);
    return effect;
}
