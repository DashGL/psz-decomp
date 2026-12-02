// FUN_0207d8dc - readable. matched: src/arm9/FUN_0207d8dc.c
/* Allocate, construct, and initialize a kind-12/13 support aura effect. */
#include <psz_menu_sys.h>

TechAura12 *TechAura12_Create(s32 req_arg, s32 level_arg, s32 extra_arg)
{
    TechAura12 *effect = psz_new(TECH_AURA12_ALLOC_SIZE);
    if (effect)
        effect = TechAura12_Ctor(effect);
    if (effect)
        TechAura12_Init(effect, req_arg, level_arg, extra_arg);
    return effect;
}
