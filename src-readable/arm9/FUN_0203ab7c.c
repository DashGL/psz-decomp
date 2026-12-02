// FUN_0203ab7c - readable. matched: src/arm9/FUN_0203ab7c.c
/* Smoothly interpolate a player actor's yaw toward its target yaw while in turn mode. */
#include <psz_stage_v5.h>

s32 PlayerActor_SmoothYawV5(PlayerActorV5 *actor)
{
    if (actor->move_mode == PLAYER_V5_YAW_MODE_TURN) {
        s32 target_yaw = actor->target_yaw;
        s32 cur_yaw = PLAYER_V5_YAW_VOL(actor);
        s32 yaw_delta = target_yaw - cur_yaw;

        if (yaw_delta > PLAYER_V5_ANGLE_HALF)
            yaw_delta = -(PLAYER_V5_ANGLE_FULL - yaw_delta);
        else if (yaw_delta < -PLAYER_V5_ANGLE_HALF)
            yaw_delta += PLAYER_V5_ANGLE_FULL;

        if (yaw_delta > PLAYER_V5_YAW_SNAP_MIN || yaw_delta < -PLAYER_V5_YAW_SNAP_MIN) {
            if (yaw_delta > PLAYER_V5_YAW_SNAP_MAX)
                PLAYER_V5_YAW_VOL(actor) = target_yaw;
            else if (yaw_delta < -PLAYER_V5_YAW_SNAP_MAX)
                PLAYER_V5_YAW_VOL(actor) = target_yaw;
            else {
                PLAYER_V5_YAW_VOL(actor) += yaw_delta / PLAYER_V5_YAW_DIVISOR;
                PLAYER_V5_YAW_VOL(actor) = PLAYER_V5_YAW_VOL(actor);
            }
        } else
            PLAYER_V5_YAW_VOL(actor) = target_yaw;
        return 1;
    }
    return 0;
}
