// FUN_0207e444 - readable. matched: src/arm9/FUN_0207e444.c
/* Allocate, construct, and initialize a kind-33 billboard burst effect. */
#include <psz_menu_sys.h>

TechFx33Burst *TechFx33Burst_Create(void * req_arg, s32 level_arg)
{
    TechFx33Burst *effect = psz_new(TECH_FX33_BURST_ALLOC_SIZE);
    if (effect)
        effect = TechFx33Burst_Ctor(effect);
    if (effect)
        TechFx33Burst_Init(effect, req_arg, level_arg);
    return effect;
}
