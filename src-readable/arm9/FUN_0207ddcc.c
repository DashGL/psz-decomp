// FUN_0207ddcc - readable. matched: src/arm9/FUN_0207ddcc.c
/* Destroy a kind-32a trail effect without freeing its memory. */
#include <psz_menu_sys.h>

TechFx32Trail *TechFx32Trail_Dtor(TechFx32Trail *effect)
{
    TechEffectBase_Dtor(effect);
    return effect;
}
