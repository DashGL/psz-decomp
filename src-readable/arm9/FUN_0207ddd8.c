// FUN_0207ddd8 - readable. matched: src/arm9/FUN_0207ddd8.c
/* Destroy a kind-32a trail effect and free its heap allocation. */
#include <psz_menu_sys.h>

TechFx32Trail *TechFx32Trail_DeletingDtor(TechFx32Trail *effect)
{
    TechEffectBase_Dtor(effect);
    psz_delete(effect);
    return effect;
}
