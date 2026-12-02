// FUN_02075e5c - readable. matched: src/arm9/FUN_02075e5c.c
/* Trigger knockback facing, blend animation, completion callback, and action state 9 on a remote player. */
#include <psz_action_ui.h>

void RemotePlayerActor_StartKnockback(PlayerActionActor *actor, u16 facing_yaw, int sub_flag)
{
    actor->facing_yaw = facing_yaw;
    if (ActionUi_TestBitEnum(actor->action_flags, ACTION_KNOCKBACK_FLAG_BIT) != ACTION_UI_FALSE) {
        PlayerActor_TryPlayBlendAnim(actor, ACTION_ANIM_KNOCKBACK_ID, actor->anim_bank_id, ACTION_ANIM_KNOCKBACK_BLEND);
        PlayerActor_PlayActionSound(actor, ACTION_SFX_KNOCKBACK_ID, 0);
    } else
        PlayerActor_TryPlayBlendAnim(actor, ACTION_ANIM_KNOCKBACK_ID, actor->anim_bank_id, 0);
    PlayerActor_SetHitCallback(actor, 0, PlayerActor_OnKnockbackEnd);
    actor->action_sub_flag = sub_flag;
    actor->action_state = ACTION_STATE_KNOCKBACK;
}
