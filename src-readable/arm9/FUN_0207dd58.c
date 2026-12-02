// FUN_0207dd58 - readable. matched: src/arm9/FUN_0207dd58.c
/* Allocate, construct, and initialize a kind-32a trail effect. */
#include <psz_menu_sys.h>

TechFx32Trail *TechFx32Trail_Create(void * req_arg, u32 level_arg)
{
    TechFx32Trail *effect = psz_new(TECH_FX32_TRAIL_ALLOC_SIZE);
    if (effect)
        effect = TechFx32Trail_Ctor(effect);
    if (effect)
        TechFx32Trail_Init(effect, req_arg, level_arg);
    return effect;
}
