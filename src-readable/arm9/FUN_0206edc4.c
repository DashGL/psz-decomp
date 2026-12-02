// FUN_0206edc4 - readable. matched: src/arm9/FUN_0206edc4.c
/* Transition a player actor into knockback action 16 with motion displacement and tick callback. */
#include <psz_gameplay_v5.h>

void PlayerActor_StartKnockbackB(PlayerActor *actor, u32 heading_ang, u32 kb_flag)
{
    VecFx32 disp;

    if (!actor->motion_ctrl)
        return;
    actor->heading = GP5_AS_U16(heading_ang);
    if (GP5_ENUM_BOOL(actor->actor_flags & PLAYER_FLAG_SPECIAL_KB)) {
        PlayerActor_PlayAction(actor, PLAYER_ACTION_KB_B, actor->anim_bank_a, 9);
        PlayerActor_TriggerSfx(actor, 123, 0);
    } else
        PlayerActor_PlayAction(actor, PLAYER_ACTION_KB_B, actor->anim_bank_a, 0);
    PlayerActor_ResetAnimPhase(actor, 0);
    MotionCtrl_GetDisplacement(actor->motion_ctrl, &disp);
    actor->pos.x += disp.x;
    actor->pos.y += disp.y;
    actor->pos.z += disp.z;
    actor->kb_flag = GP5_AS_U8(kb_flag);
    actor->state = PLAYER_STATE_KB_B;
    PlayerActor_SetUpdateCallback(actor, PlayerActor_KnockbackTickB);
}
