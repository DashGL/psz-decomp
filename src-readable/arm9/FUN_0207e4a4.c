// FUN_0207e4a4 - readable. matched: src/arm9/FUN_0207e4a4.c
/* Destroy a kind-33 billboard burst effect and free its heap allocation. */
#include <psz_menu_sys.h>

TechFx33Burst *TechFx33Burst_DeletingDtor(TechFx33Burst *effect)
{
    TechEffectBase_Dtor(effect);
    psz_delete(effect);
    return effect;
}
