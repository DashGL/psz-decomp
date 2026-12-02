// FUN_0207d920 - readable. matched: src/arm9/FUN_0207d920.c
/* Destroy a kind-12/13 support aura effect without freeing its memory. */
#include <psz_menu_sys.h>

TechAura12 *TechAura12_Dtor(TechAura12 *effect)
{
    TechAuraBase_Dtor(effect);
    return effect;
}
