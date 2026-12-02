// FUN_0207cbf4 - readable. matched: src/arm9/FUN_0207cbf4.c
/* Allocate, construct, and initialize a kind-23 technique projectile. */
#include <psz_menu_sys.h>

TechProjExt1 *TechProj23_Create(void * req_arg, u32 level_arg)
{
    TechProjExt1 *effect = psz_new(TECH_PROJ23_ALLOC_SIZE);
    if (effect)
        effect = TechProj23_Ctor(effect);
    if (effect)
        TechProj23_Init(effect, req_arg, level_arg);
    return effect;
}
