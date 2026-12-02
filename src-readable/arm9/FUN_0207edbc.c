// FUN_0207edbc - readable. matched: src/arm9/FUN_0207edbc.c
/* Allocate, construct, and initialize a kind-34 expanding effect. */
#include <psz_menu_sys.h>

TechFxExpand *TechFxExpand_Create(void *req_arg, s32 val_a, s32 val_b, s32 val_c)
{
    TechFxExpand *effect = psz_new(TECH_FX_EXPAND_ALLOC_SIZE);
    if (effect)
        effect = TechFxExpand_Ctor(effect);
    if (effect)
        TechFxExpand_Init(effect, req_arg, val_a, val_b, val_c);
    return effect;
}
