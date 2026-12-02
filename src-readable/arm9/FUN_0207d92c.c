// FUN_0207d92c - readable. matched: src/arm9/FUN_0207d92c.c
/* Destroy a kind-12/13 support aura effect and free its heap allocation. */
#include <psz_menu_sys.h>

TechAura12 *TechAura12_DeletingDtor(TechAura12 *effect)
{
    TechAuraBase_Dtor(effect);
    psz_delete(effect);
    return effect;
}
