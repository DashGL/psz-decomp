// FUN_0207da6c - readable. matched: src/arm9/FUN_0207da6c.c
/* Destroy a kind-31 field effect without freeing its memory. */
#include <psz_menu_sys.h>

TechFx31 *TechFx31_Dtor(TechFx31 *effect)
{
    TechEffectBase_Dtor(effect);
    return effect;
}
