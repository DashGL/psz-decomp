// FUN_0207d90c - readable. matched: src/arm9/FUN_0207d90c.c
/* Construct a kind-12/13 support aura effect and assign its vtable. */
#include <psz_menu_sys.h>

TechAura12 *TechAura12_Ctor(TechAura12 *aura)
{
    TechAuraBase_Ctor(aura);
    aura->base.vtable = g_TechAura12Vtable;
    return aura;
}
