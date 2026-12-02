// FUN_0207ec5c - readable. matched: src/arm9/FUN_0207ec5c.c
/* Construct a rising vertical sub-effect with zero initial rise speed. */
#include <psz_menu_sys.h>

TechFxRise *TechFxRise_Ctor(TechFxRise *effect)
{
    TechEffectBase_Ctor(effect);
    effect->base.vtable = g_TechFxRiseVtable;
    effect->rise_speed = 0;
    return effect;
}
