// FUN_0207da78 - readable. matched: src/arm9/FUN_0207da78.c
/* Destroy a kind-31 field effect and free its heap allocation. */
#include <psz_menu_sys.h>

TechFx31 *TechFx31_DeletingDtor(TechFx31 *effect)
{
    TechEffectBase_Dtor(effect);
    psz_delete(effect);
    return effect;
}
