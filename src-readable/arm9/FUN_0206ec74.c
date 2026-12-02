// FUN_0206ec74 - readable. matched: src/arm9/FUN_0206ec74.c
/* Apply facing yaw and advance from attack state 9 to combo-2 when unlocked. */
#include <psz_field_ai.h>

void PlayerAction_TryEnterCombo2(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg)
{
    actor->yaw = target_yaw;
    if (actor->state == FIELD_PLAYER_STATE_ATTACK && !PlayerActor_IsInAnimLoadState(actor))
        PlayerAction_EnterCombo2(actor, target_yaw, sub_arg);
}
