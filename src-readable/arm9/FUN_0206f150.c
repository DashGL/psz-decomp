// FUN_0206f150 - readable. matched: src/arm9/FUN_0206f150.c
/* Set strafe speed (halved under slow-walk flag) and transition to left or right strafe. */
#include <psz_field_ai.h>

void PlayerAction_EnterStrafe(FieldPlayerActor *actor, s32 strafe_dir, s32 move_speed)
{
    actor->move_speed = move_speed;
    if (PlayerActor_IsInAnimLoadState(actor))
        return;
    if (FIELD_FLAG_TEST(actor->actor_flags, FIELD_PLAYER_FLAG_SLOW_WALK))
        actor->move_speed >>= 1;
    if (strafe_dir == FIELD_PLAYER_STRAFE_LEFT && actor->state != FIELD_PLAYER_STATE_STRAFE_L) {
        if (PlayerActor_TryPlayBankAnim(actor, FIELD_PLAYER_ANIM_STRAFE_L, actor->anim_speed, FIELD_PLAYER_BLEND_STD))
            actor->state = FIELD_PLAYER_STATE_STRAFE_L;
    } else if (strafe_dir == FIELD_PLAYER_STRAFE_RIGHT && actor->state != FIELD_PLAYER_STATE_STRAFE_R) {
        if (PlayerActor_TryPlayBankAnim(actor, FIELD_PLAYER_ANIM_STRAFE_R, actor->anim_speed, FIELD_PLAYER_BLEND_STD))
            actor->state = FIELD_PLAYER_STATE_STRAFE_R;
    }
}
