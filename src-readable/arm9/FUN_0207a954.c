// FUN_0207a954 - readable. matched: src/arm9/FUN_0207a954.c
/* Allocate, construct, and initialize a kind-17 technique projectile. */
#include <psz_menu_sys.h>

TechProj17 *TechProj17_Create(s32 req_arg, s32 level_arg, s32 extra_arg)
{
    TechProj17 *effect = psz_new(TECH_PROJ17_ALLOC_SIZE);
    if (effect)
        effect = TechProj17_Ctor(effect);
    if (effect)
        TechProj17_Init(effect, req_arg, level_arg, extra_arg);
    return effect;
}
