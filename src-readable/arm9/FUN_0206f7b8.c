// FUN_0206f7b8 - readable. matched: src/arm9/FUN_0206f7b8.c
/* Start run animation 4 and enter run state 1 when the player is unlocked. */
#include <psz_field_ai.h>

void PlayerAction_EnterRun(FieldPlayerActor *actor)
{
    if (!PlayerActor_IsInAnimLoadState(actor)) {
        if (PlayerActor_TryPlayBankAnim(actor, FIELD_PLAYER_ANIM_RUN, actor->run_anim_speed, 0))
            actor->state = FIELD_PLAYER_STATE_RUN;
    }
}
