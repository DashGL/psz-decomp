// FUN_0207e084 - readable. matched: src/arm9/FUN_0207e084.c
/* Allocate, construct, and initialize a kind-32b technique projectile. */
#include <psz_menu_sys.h>

TechProj32 *TechProj32_Create(void * req_arg, u32 level_arg)
{
    TechProj32 *effect = psz_new(TECH_PROJ32_ALLOC_SIZE);
    if (effect)
        effect = TechProj32_Ctor(effect);
    if (effect)
        TechProj32_Init(effect, req_arg, level_arg);
    return effect;
}
