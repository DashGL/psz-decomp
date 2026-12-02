// FUN_0207ec24 - readable. matched: src/arm9/FUN_0207ec24.c
/* Allocate, construct, and initialize a rising vertical sub-effect. */
#include <psz_menu_sys.h>

TechFxRise *TechFxRise_Create(void *req_arg, s32 val_a, s32 val_b, s32 val_c)
{
    TechFxRise *effect = psz_new(TECH_FX_RISE_ALLOC_SIZE);
    if (effect)
        effect = TechFxRise_Ctor(effect);
    if (effect)
        TechFxRise_Init(effect, req_arg, val_a, val_b, val_c);
    return effect;
}
