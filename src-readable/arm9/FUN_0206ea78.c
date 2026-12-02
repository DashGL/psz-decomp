// FUN_0206ea78 - readable. matched: src/arm9/FUN_0206ea78.c
/* Clear animation loop and enter special action when the player is not animation-locked. */
#include <psz_field_ai.h>

void PlayerAction_TryEnterSpecial(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg)
{
    if (!PlayerActor_IsInAnimLoadState(actor)) {
        PlayerActor_TrySetAnimLoop(actor, 0);
        PlayerAction_EnterSpecial(actor, target_yaw, sub_arg);
    }
}
