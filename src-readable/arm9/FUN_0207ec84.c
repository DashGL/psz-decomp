// FUN_0207ec84 - readable. matched: src/arm9/FUN_0207ec84.c
/* Destroy a rising vertical sub-effect and free its heap allocation. */
#include <psz_menu_sys.h>

TechFxRise *TechFxRise_DeletingDtor(TechFxRise *effect)
{
    TechEffectBase_Dtor(effect);
    psz_delete(effect);
    return effect;
}
