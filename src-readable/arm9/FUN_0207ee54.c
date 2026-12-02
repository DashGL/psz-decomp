// FUN_0207ee54 - readable. matched: src/arm9/FUN_0207ee54.c
/* Destroy a kind-34 expanding effect without freeing its memory. */
#include <psz_menu_sys.h>

TechFxExpand *TechFxExpand_Dtor(TechFxExpand *effect)
{
    TechEffectBase_Dtor(effect);
    return effect;
}
