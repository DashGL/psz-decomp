// FUN_0204a000 - readable. matched: src/arm9/FUN_0204a000.c
/* Allocate, construct, and configure a 284-byte aura effect object from a parameter block. */
#include <psz_game_v6.h>

void *AuraEffect_CreateAndInit(u32 *init_params)
{
    G6AuraInitView *effect = psz_new(G6_AURA_EFFECT_SIZE);

    if (effect)
        effect = AuraEffect_Ctor(effect);
    if (effect)
        AuraEffect_Configure(effect, init_params);
    return effect;
}
