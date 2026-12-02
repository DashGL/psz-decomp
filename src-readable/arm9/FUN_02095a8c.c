// FUN_02095a8c - readable. matched: src/arm9/FUN_02095a8c.c
/* Return whether the player actor's current attack animation frame lies within its active hit window. */
#include <psz_ui_v4.h>

s32 NetPlayerActor_IsInAttackWindow(NetPlayerActor *actor)
{
    if (Ui_InRangeU32(actor->actor_state, NET_ACTOR_STATE_ATTACK_A, NET_PLAYER_ATTACK_SPAN)) {
        PlayerAttackMotionDesc *motion_desc = PlayerActor_GetAttackDesc(actor, actor->attack_id);

        if (motion_desc && actor->anim_ctrl) {
            s32 cur_frame = PlayerAnim_GetCurrentFrameFx32(actor->anim_ctrl, 0);

            if (Ui_ShiftFramesFx32(motion_desc->start_frame) <= cur_frame && cur_frame <= Ui_ShiftFramesFx32(motion_desc->end_frame))
                return 1;
        }
    }
    return 0;
}
