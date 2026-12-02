// FUN_0206eef0 - readable. matched: src/arm9/FUN_0206eef0.c
/* Start attack animation 12 (with boost SFX when flagged), enter state 9, and bind callback. */
#include <psz_field_ai.h>

void PlayerAction_EnterAttack(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg)
{
    u32 boosted;

    actor->yaw = target_yaw;
    boosted = FIELD_IS_NONZERO(actor->actor_flags & FIELD_PLAYER_FLAG_BOOST);
    if (boosted) {
        PlayerActor_TryPlayBlendAnim(actor, FIELD_PLAYER_ANIM_ATTACK, actor->anim_speed, FIELD_PLAYER_BOOST_BLEND);
        PlayerActor_PlayActionSound(actor, FIELD_PLAYER_BOOST_SFX_ID, 0);
    } else
        PlayerActor_TryPlayBlendAnim(actor, FIELD_PLAYER_ANIM_ATTACK, actor->anim_speed, 0);
    PlayerActor_TrySetAnimLoop(actor, 0);
    actor->action_sub_arg = sub_arg;
    actor->state = FIELD_PLAYER_STATE_ATTACK;
    PlayerActor_SetAttackCallback(actor, FIELD_FN_PTR(PlayerAction_AttackCallback));
}
