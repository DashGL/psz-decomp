// FUN_0203dfa8 - readable. matched: src/arm9/FUN_0203dfa8.c
/* Smoothly rotate a player actor's yaw and aim yaw toward the active lock-on target position. */
#include <psz_stage_v5.h>

void PlayerActor_TrackLockOnYawV5(PlayerActorV5 *actor)
{
    VecFx32 lock_pos;
    VecFx32 target_pos;

    if (PlayerActor_GetLockOnPosV5(actor, &lock_pos) == 1
        && actor->lockon_mode == PLAYER_V5_LOCKON_ACTIVE) {
        s32 cur_yaw;
        s32 yaw_delta;
        s32 goal_yaw;

        vec3_set(&target_pos, lock_pos.x, lock_pos.y, lock_pos.z);
        actor->target_yaw = PlayerActor_CalcYawToPosV5(actor, &target_pos);
        cur_yaw = actor->yaw;
        goal_yaw = actor->target_yaw;
        yaw_delta = goal_yaw - cur_yaw;
        if (yaw_delta > PLAYER_V5_ANGLE_HALF)
            yaw_delta = -(PLAYER_V5_ANGLE_FULL - yaw_delta);
        else if (yaw_delta < -PLAYER_V5_ANGLE_HALF)
            yaw_delta += PLAYER_V5_ANGLE_FULL;
        if (yaw_delta > PLAYER_V5_YAW_LOCK_EPS || yaw_delta < -PLAYER_V5_YAW_LOCK_EPS)
            actor->yaw = cur_yaw + (yaw_delta >> 3);
        else
            actor->yaw = goal_yaw;
        actor->aim_yaw = actor->yaw;
    }
}
