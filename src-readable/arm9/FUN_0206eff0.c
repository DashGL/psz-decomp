// FUN_0206eff0 - readable. matched: src/arm9/FUN_0206eff0.c
/* Start heavy attack animation 14 (with boost SFX when flagged) and enter state 9. */
#include <psz_field_ai.h>

void PlayerAction_EnterHeavyAttack(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg)
{
    actor->yaw = target_yaw;
    if (FIELD_FLAG_TEST(actor->actor_flags, FIELD_PLAYER_FLAG_BOOST)) {
        PlayerActor_TryPlayBlendAnim(actor, FIELD_PLAYER_ANIM_HEAVY, actor->anim_speed, FIELD_PLAYER_BOOST_BLEND);
        PlayerActor_PlayActionSound(actor, FIELD_PLAYER_BOOST_SFX_ID, 0);
    } else
        PlayerActor_TryPlayBlendAnim(actor, FIELD_PLAYER_ANIM_HEAVY, actor->anim_speed, 0);
    PlayerActor_TrySetAnimLoop(actor, 0);
    actor->action_sub_arg = sub_arg;
    actor->state = FIELD_PLAYER_STATE_ATTACK;
}
