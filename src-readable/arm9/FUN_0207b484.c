// FUN_0207b484 - readable. matched: src/arm9/FUN_0207b484.c
/* Allocate, construct, and initialize a kind-20 multi-segment bolt effect. */
#include <psz_menu_sys.h>

TechBolt20 *TechBolt20_Create(s32 req_arg, s32 level_arg, s32 extra_arg)
{
    TechBolt20 *effect = psz_new(TECH_BOLT20_ALLOC_SIZE);
    if (effect)
        effect = TechBolt20_Ctor(effect);
    if (effect)
        TechBolt20_Init(effect, req_arg, level_arg, extra_arg);
    return effect;
}
