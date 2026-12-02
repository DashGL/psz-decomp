// FUN_0206f250 - readable. matched: src/arm9/FUN_0206f250.c
/* Start technique cast animation 18, enter state 13, store tech args, and bind callback. */
#include <psz_field_ai.h>

extern u8 g_TechCastCallback[];

void PlayerAction_EnterTechCast(FieldPlayerActor *actor, u32 move_yaw, u32 param_a, u32 sub_arg, u32 param_c, u32 param_d)
{
    actor->move_yaw = move_yaw;
    if (PlayerActor_TryPlayBlendAnim(actor, FIELD_PLAYER_ANIM_TECH, actor->anim_speed, 0) &&
        !PlayerActor_IsInAnimLoadState(actor)) {
        actor->action_sub_arg = sub_arg;
        actor->state = FIELD_PLAYER_STATE_TECH;
        actor->tech_param_a = param_a;
        actor->tech_param_c = param_c;
        actor->tech_param_d = param_d;
        PlayerActor_SetAttackCallback(actor, g_TechCastCallback);
    }
}
