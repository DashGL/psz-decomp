// FUN_02070fe4 - readable. matched: src/arm9/FUN_02070fe4.c
/* Reset the follow camera yaw offset to a half-turn (180 degrees). */
#include <psz_action_ui.h>

void FollowCamera_ResetYawOffset(FollowCamera *cam)
{
    cam->yaw_offset = HALF_TURN_ANGLE_UNITS;
}
