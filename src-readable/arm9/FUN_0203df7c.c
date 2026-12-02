// FUN_0203df7c - readable. matched: src/arm9/FUN_0203df7c.c
/* Reset the player actor's three combo limits to 5 and clear all four combo state bytes. */
#include <psz_stage_ext.h>

void PlayerActor_ResetComboState(PlayerActorExt *actor)
{
    actor->combo_limits[0] = PLAYER_COMBO_RESET_VAL;
    actor->combo_limits[1] = PLAYER_COMBO_RESET_VAL;
    actor->combo_limits[2] = PLAYER_COMBO_RESET_VAL;
    actor->combo_bytes[0] = 0;
    actor->combo_bytes[1] = 0;
    actor->combo_bytes[2] = 0;
    actor->combo_bytes[3] = 0;
}
