// FUN_02071354 - readable. matched: src/arm9/FUN_02071354.c
/* Lock the follow camera target yaw opposite a heading angle and enter locked mode. */
#include <psz_action_ui.h>

void FollowCamera_LockYawBehind(FollowCamera *cam, u32 heading_yaw)
{
    cam->target_yaw = heading_yaw + HALF_TURN_ANGLE_UNITS;
    cam->lock_mode = CAMERA_LOCK_MODE_BEHIND;
}
