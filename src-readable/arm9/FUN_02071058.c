// FUN_02071058 - readable. matched: src/arm9/FUN_02071058.c
/* Set the follow camera target yaw (and current yaw unless locked) and clear transition state. */
#include <psz_action_ui.h>

void FollowCamera_SetYawUnlocked(FollowCamera *cam, u32 yaw)
{
    if (cam->lock_mode != CAMERA_LOCK_MODE_BEHIND)
        cam->curr_yaw = yaw;
    cam->target_yaw = yaw;
    cam->transition.flags = 0;
}
