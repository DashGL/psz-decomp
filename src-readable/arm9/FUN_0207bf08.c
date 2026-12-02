// FUN_0207bf08 - readable. matched: src/arm9/FUN_0207bf08.c
/* Allocate, construct, and initialize a kind-21 chain technique effect. */
#include <psz_menu_sys.h>

TechChain21 *TechChain21_Create(s32 req_arg, s32 level_arg, s32 extra_arg)
{
    TechChain21 *effect = psz_new(TECH_CHAIN21_ALLOC_SIZE);
    if (effect)
        effect = TechChain21_Ctor(effect);
    if (effect)
        TechChain21_Init(effect, req_arg, level_arg, extra_arg);
    return effect;
}
