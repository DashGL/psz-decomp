// FUN_0206fd64 - readable. matched: src/arm9/FUN_0206fd64.c
/* Start guard-out animation 11, clear guard flags, reset speed, and return to idle state 0. */
#include <psz_field_ai.h>

void PlayerAction_ExitGuard(FieldPlayerActor *actor)
{
    if (!PlayerActor_IsBusyCombatState(actor) && !PlayerActor_IsInAnimLoadState(actor)) {
        if (PlayerActor_TryPlayBlendAnim(actor, FIELD_PLAYER_ANIM_GUARD_OUT, actor->run_anim_speed, 0)) {
            actor->actor_flags &= ~FIELD_PLAYER_FLAG_GUARD_A;
            actor->actor_flags &= ~FIELD_PLAYER_FLAG_GUARD_B;
            PlayerActor_TrySetAnimSpeed(actor, 0);
            actor->state = FIELD_PLAYER_STATE_IDLE;
        }
    }
}
