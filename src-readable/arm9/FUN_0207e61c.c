// FUN_0207e61c - readable. matched: src/arm9/FUN_0207e61c.c
/* Allocate, construct, and initialize a kind-102 arcing technique projectile. */
#include <psz_menu_sys.h>

TechProjExt2 *TechProj102_Create(s32 req_arg, s32 level_arg)
{
    TechProjExt2 *effect = psz_new(TECH_PROJ102_ALLOC_SIZE);
    if (effect)
        effect = TechProj102_Ctor(effect);
    if (effect)
        TechProj102_Init(effect, req_arg, level_arg);
    return effect;
}
