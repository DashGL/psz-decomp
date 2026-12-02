// FUN_0207d2ac - readable. matched: src/arm9/FUN_0207d2ac.c
/* Allocate, construct, and initialize a kind-25 technique projectile. */
#include <psz_menu_sys.h>

TechProjExt1 *TechProj25_Create(void * req_arg, u32 level_arg)
{
    TechProjExt1 *effect = psz_new(TECH_PROJ25_ALLOC_SIZE);
    if (effect)
        effect = TechProj25_Ctor(effect);
    if (effect)
        TechProj25_Init(effect, req_arg, level_arg);
    return effect;
}
