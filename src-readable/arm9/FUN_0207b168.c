// FUN_0207b168 - readable. matched: src/arm9/FUN_0207b168.c
/* Allocate, construct, and initialize a kind-19 technique projectile. */
#include <psz_menu_sys.h>

TechProj19 *TechProj19_Create(s32 req_arg, s32 level_arg)
{
    TechProj19 *effect = psz_new(TECH_PROJ19_ALLOC_SIZE);
    if (effect)
        effect = TechProj19_Ctor(effect);
    if (effect)
        TechProj19_Init(effect, req_arg, level_arg);
    return effect;
}
