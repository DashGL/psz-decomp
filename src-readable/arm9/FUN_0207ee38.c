// FUN_0207ee38 - readable. matched: src/arm9/FUN_0207ee38.c
/* Construct a kind-34 expanding effect with zero initial expansion step. */
#include <psz_menu_sys.h>

TechFxExpand *TechFxExpand_Ctor(TechFxExpand *effect)
{
    TechEffectBase_Ctor(effect);
    effect->base.vtable = g_TechFxExpandVtable;
    effect->scale_step = 0;
    return effect;
}
