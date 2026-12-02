// FUN_0207b584 - readable. matched: src/arm9/FUN_0207b584.c
/* Destroy a kind-20 bolt effect and free its heap allocation. */
#include <psz_menu_sys.h>

TechBolt20 *TechBolt20_DeletingDtor(TechBolt20 *effect)
{
    TechEffectBase_Dtor(effect);
    psz_delete(effect);
    return effect;
}
