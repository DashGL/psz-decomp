// FUN_0207ec78 - readable. matched: src/arm9/FUN_0207ec78.c
/* Destroy a rising vertical sub-effect without freeing its memory. */
#include <psz_menu_sys.h>

TechFxRise *TechFxRise_Dtor(TechFxRise *effect)
{
    TechEffectBase_Dtor(effect);
    return effect;
}
