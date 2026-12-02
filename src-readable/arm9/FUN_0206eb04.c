// FUN_0206eb04 - readable. matched: src/arm9/FUN_0206eb04.c
/* Apply facing yaw and enter combo-1 when the player is not animation-locked. */
#include <psz_field_ai.h>

void PlayerAction_TryEnterCombo1(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg)
{
    actor->yaw = target_yaw;
    if (!PlayerActor_IsInAnimLoadState(actor))
        PlayerAction_EnterCombo1(actor, target_yaw, sub_arg);
}
