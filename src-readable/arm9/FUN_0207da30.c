// FUN_0207da30 - readable. matched: src/arm9/FUN_0207da30.c
/* Construct a kind-31 field effect and reset its offset vector and timers. */
#include <psz_menu_sys.h>

TechFx31 *TechFx31_Ctor(TechFx31 *effect)
{
    TechEffectBase_Ctor(effect);
    effect->base.vtable = g_TechFx31Vtable;
    effect->offset_vec = g_TechZeroVec;
    effect->timer = 0;
    effect->angle = 0;
    effect->state = 0;
    return effect;
}
