// FUN_0207a670 - readable. matched: src/arm9/FUN_0207a670.c
/* Allocate, construct, and initialize a kind-16 technique projectile. */
#include <psz_menu_sys.h>

TechProjExt2 *TechProj16_Create(s32 req_arg, s32 level_arg)
{
    TechProjExt2 *effect = psz_new(TECH_PROJ16_ALLOC_SIZE);
    if (effect)
        effect = TechProj16_Ctor(effect);
    if (effect)
        TechProj16_Init(effect, req_arg, level_arg);
    return effect;
}
