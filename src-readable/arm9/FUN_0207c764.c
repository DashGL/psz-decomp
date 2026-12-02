// FUN_0207c764 - readable. matched: src/arm9/FUN_0207c764.c
/* Allocate, construct, and initialize a kind-22 technique projectile. */
#include <psz_menu_sys.h>

TechProj22 *TechProj22_Create(s32 req_arg, s32 level_arg)
{
    TechProj22 *effect = psz_new(TECH_PROJ22_ALLOC_SIZE);
    if (effect)
        effect = TechProj22_Ctor(effect);
    if (effect)
        TechProj22_Init(effect, req_arg, level_arg);
    return effect;
}
