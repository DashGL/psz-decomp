// FUN_020956f4 - readable. matched: src/arm9/FUN_020956f4.c
/* Update yaw, enter attack action, play the matching blend animation/SE, and clear hit_step_flag. */
#include <psz_msg_ui.h>

void UiPlayer_StartAttackAnim(UiPlayerActor *actor, u16 attack_yaw, int attack_arg)
{
    actor->yaw = attack_yaw;
    if (actor->action_state != UI_ACTOR_STATE_EMOTE && !PlayerActor_IsInAnimLoadState(actor)) {
        PlayerAction_EnterAttack(actor, attack_yaw, attack_arg);
        if (MsgUi_BoolEnum(actor->actor_flags & UI_ACTOR_SPECIAL_ATTACK_BIT)) {
            PlayerActor_TryPlayBlendAnim(actor, 21, actor->anim_set_id, 9);
            PlayerActor_PlayActionSound(actor, 123, 0);
        } else
            PlayerActor_TryPlayBlendAnim(actor, 21, actor->anim_set_id, 1);
        actor->hit_step_flag = 0;
    }
}
