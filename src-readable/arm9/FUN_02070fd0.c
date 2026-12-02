// FUN_02070fd0 - readable. matched: src/arm9/FUN_02070fd0.c
/* Store the wrapping difference between current and base camera yaw into yaw_offset. */
#include <psz_action_ui.h>

void FollowCamera_UpdateYawOffset(FollowCamera *cam)
{
    cam->yaw_offset = cam->curr_yaw - cam->base_yaw;
}
