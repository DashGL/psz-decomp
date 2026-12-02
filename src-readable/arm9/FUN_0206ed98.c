// FUN_0206ed98 - readable. matched: src/arm9/FUN_0206ed98.c
/* Apply facing yaw and advance from combo-2 state 10 to combo-3 when unlocked. */
#include <psz_field_ai.h>

void PlayerAction_TryEnterCombo3(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg)
{
    actor->yaw = target_yaw;
    if (actor->state == FIELD_PLAYER_STATE_COMBO2 && !PlayerActor_IsInAnimLoadState(actor))
        PlayerAction_EnterCombo3(actor, target_yaw, sub_arg);
}
