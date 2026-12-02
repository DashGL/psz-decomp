// FUN_0207d798 - readable. matched: src/arm9/FUN_0207d798.c
/* Construct a kind-29/30 aura effect and clear its callback-bound flag. */
#include <psz_menu_sys.h>

TechAura29 *TechAura29_Ctor(TechAura29 *aura)
{
    TechAuraBase_Ctor(aura);
    aura->base.vtable = g_TechAura29Vtable;
    aura->callback_bound = 0;
    return aura;
}
