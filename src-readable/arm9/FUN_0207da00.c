// FUN_0207da00 - readable. matched: src/arm9/FUN_0207da00.c
/* Allocate, construct, and initialize a kind-31 field effect. */
#include <psz_menu_sys.h>

TechFx31 *TechFx31_Create(s32 req_arg, s32 level_arg, s32 extra_arg)
{
    TechFx31 *effect = psz_new(TECH_FX31_ALLOC_SIZE);
    if (effect)
        effect = TechFx31_Ctor(effect);
    if (effect)
        TechFx31_Init(effect, req_arg, level_arg, extra_arg);
    return effect;
}
