// FUN_0207b578 - readable. matched: src/arm9/FUN_0207b578.c
/* Destroy a kind-20 bolt effect without freeing its memory. */
#include <psz_menu_sys.h>

TechBolt20 *TechBolt20_Dtor(TechBolt20 *effect)
{
    TechEffectBase_Dtor(effect);
    return effect;
}
