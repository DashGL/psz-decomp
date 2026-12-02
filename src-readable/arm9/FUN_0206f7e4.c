// FUN_0206f7e4 - readable. matched: src/arm9/FUN_0206f7e4.c
/* Start dash animation 12 and enter dash state 2 when the player is unlocked. */
#include <psz_field_ai.h>

void PlayerAction_EnterDash(FieldPlayerActor *actor)
{
    if (!PlayerActor_IsInAnimLoadState(actor)) {
        if (PlayerActor_TryPlayBankAnim(actor, FIELD_PLAYER_ANIM_ATTACK, actor->anim_speed, FIELD_PLAYER_BLEND_STD))
            actor->state = FIELD_PLAYER_STATE_DASH;
    }
}
