// FUN_0207d7b4 - readable. matched: src/arm9/FUN_0207d7b4.c
/* Destroy a kind-29/30 aura effect without freeing its memory. */
#include <psz_menu_sys.h>

TechAura29 *TechAura29_Dtor(TechAura29 *effect)
{
    TechAuraBase_Dtor(effect);
    return effect;
}
