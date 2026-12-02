// FUN_0207ee60 - readable. matched: src/arm9/FUN_0207ee60.c
/* Destroy a kind-34 expanding effect and free its heap allocation. */
#include <psz_menu_sys.h>

TechFxExpand *TechFxExpand_DeletingDtor(TechFxExpand *effect)
{
    TechEffectBase_Dtor(effect);
    psz_delete(effect);
    return effect;
}
