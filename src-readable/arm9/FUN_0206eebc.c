// FUN_0206eebc - readable. matched: src/arm9/FUN_0206eebc.c
/* Apply facing yaw and enter attack state 9 when not already attacking and unlocked. */
#include <psz_field_ai.h>

void PlayerAction_TryEnterAttack(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg)
{
    actor->yaw = target_yaw;
    if (actor->state != FIELD_PLAYER_STATE_ATTACK && !PlayerActor_IsInAnimLoadState(actor)) {
        PlayerActor_TrySetAnimLoop(actor, 0);
        PlayerAction_EnterAttack(actor, target_yaw, sub_arg);
    }
}
