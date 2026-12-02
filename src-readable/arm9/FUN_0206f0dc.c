// FUN_0206f0dc - readable. matched: src/arm9/FUN_0206f0dc.c
/* Set walk speed (halved under slow-walk flag) and transition into walk state 3. */
#include <psz_field_ai.h>

void PlayerAction_EnterWalk(FieldPlayerActor *actor, u32 move_yaw, s32 move_speed)
{
    actor->move_speed = move_speed;
    if (FIELD_FLAG_TEST(actor->actor_flags, FIELD_PLAYER_FLAG_SLOW_WALK))
        actor->move_speed >>= 1;
    actor->move_yaw = move_yaw;
    if (actor->state != FIELD_PLAYER_STATE_WALK && !PlayerActor_IsInAnimLoadState(actor)) {
        if (PlayerActor_TryPlayBankAnim(actor, FIELD_PLAYER_ANIM_WALK, actor->anim_speed, FIELD_PLAYER_BLEND_STD)) {
            actor->state = FIELD_PLAYER_STATE_WALK;
            actor->walk_flag_a = 1;
            actor->walk_flag_b = 1;
        }
    }
    actor->walk_sub_state = FIELD_PLAYER_SUBSTATE_NONE;
}
