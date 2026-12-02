// FUN_0207ae64 - readable. matched: src/arm9/FUN_0207ae64.c
/* Allocate, construct, and initialize a kind-18 technique projectile. */
#include <psz_menu_sys.h>

TechProjExt2 *TechProj18_Create(s32 req_arg, s32 level_arg)
{
    TechProjExt2 *effect = psz_new(TECH_PROJ18_ALLOC_SIZE);
    if (effect)
        effect = TechProj18_Ctor(effect);
    if (effect)
        TechProj18_Init(effect, req_arg, level_arg);
    return effect;
}
