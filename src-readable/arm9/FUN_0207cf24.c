// FUN_0207cf24 - readable. matched: src/arm9/FUN_0207cf24.c
/* Allocate, construct, and initialize a kind-24 technique projectile. */
#include <psz_menu_sys.h>

TechProjExt2 *TechProj24_Create(s32 req_arg, s32 level_arg)
{
    TechProjExt2 *effect = psz_new(TECH_PROJ24_ALLOC_SIZE);
    if (effect)
        effect = TechProj24_Ctor(effect);
    if (effect)
        TechProj24_Init(effect, req_arg, level_arg);
    return effect;
}
