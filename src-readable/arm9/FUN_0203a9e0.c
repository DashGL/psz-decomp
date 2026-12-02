// FUN_0203a9e0 - readable. matched: src/arm9/FUN_0203a9e0.c
/* Initialize default combat parameter multipliers, randomized power roll, and boost flag for a player. */
#include <psz_stage_v4.h>

void PlayerActor_InitCombatParams(PlayerAppearanceV4 *actor, PlayerCombatParamsV4 *params)
{
    params->head_a = 0;
    params->head_b = 0;
    params->rand_power = FieldRand_ModV4(PLAYER_COMBAT_RAND_BASE) + PLAYER_COMBAT_RAND_BASE;
    params->hit_mult_a = 1;
    params->hit_mult_b = 1;
    params->scale_a = FX32_ONE;
    params->scale_b = FX32_ONE;
    params->rate_a = PLAYER_COMBAT_RAND_BASE;
    params->rate_b = PLAYER_COMBAT_RAND_BASE;
    params->rate_c = PLAYER_COMBAT_RAND_BASE;
    params->scale_c = FX32_ONE;
    params->flag_a = 1;
    params->flag_b = 1;
    params->flag_c = 1;
    if (actor->combat_boost_flag)
        params->combat_flags |= STAGE_MODEL_FLAG_ACTIVE;
}
