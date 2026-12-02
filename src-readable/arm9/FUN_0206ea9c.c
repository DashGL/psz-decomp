// FUN_0206ea9c - readable. matched: src/arm9/FUN_0206ea9c.c
/* Start special animation 17, lock actions, enter state 12, and register special callback. */
#include <psz_field_ai.h>

extern u8 g_SpecialAttackCallback[];

void PlayerAction_EnterSpecial(FieldPlayerActor *actor, u32 target_yaw, u32 sub_arg)
{
    actor->yaw = target_yaw;
    PlayerActor_TryPlayBlendAnim(actor, FIELD_PLAYER_ANIM_SPECIAL, actor->anim_speed, 0);
    actor->actor_flags |= FIELD_PLAYER_FLAG_ACTION_LOCK;
    actor->state = FIELD_PLAYER_STATE_SPECIAL;
    actor->action_sub_arg = sub_arg;
    PlayerActor_SetAttackCallback(actor, g_SpecialAttackCallback);
}
