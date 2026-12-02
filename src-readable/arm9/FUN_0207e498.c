// FUN_0207e498 - readable. matched: src/arm9/FUN_0207e498.c
/* Destroy a kind-33 billboard burst effect without freeing its memory. */
#include <psz_menu_sys.h>

TechFx33Burst *TechFx33Burst_Dtor(TechFx33Burst *effect)
{
    TechEffectBase_Dtor(effect);
    return effect;
}
