// FUN_0206fd10 - readable. matched: src/arm9/FUN_0206fd10.c
/* Start guard-in animation 10, set guard flags, and enter guard state 14. */
#include <psz_field_ai.h>

void PlayerAction_EnterGuard(FieldPlayerActor *actor)
{
    if (!PlayerActor_IsBusyCombatState(actor) && !PlayerActor_IsInAnimLoadState(actor)) {
        if (PlayerActor_TryPlayBankAnim(actor, FIELD_PLAYER_ANIM_GUARD_IN, actor->run_anim_speed, FIELD_PLAYER_BLEND_STD)) {
            actor->actor_flags |= FIELD_PLAYER_FLAG_GUARD_A;
            actor->actor_flags |= FIELD_PLAYER_FLAG_GUARD_B;
            actor->state = FIELD_PLAYER_STATE_GUARD;
        }
    }
}
