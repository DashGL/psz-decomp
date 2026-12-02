// FUN_0207d7c0 - readable. matched: src/arm9/FUN_0207d7c0.c
/* Destroy a kind-29/30 aura effect and free its heap allocation. */
#include <psz_menu_sys.h>

TechAura29 *TechAura29_DeletingDtor(TechAura29 *effect)
{
    TechAuraBase_Dtor(effect);
    psz_delete(effect);
    return effect;
}
