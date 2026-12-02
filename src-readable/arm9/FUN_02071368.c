// FUN_02071368 - readable. matched: src/arm9/FUN_02071368.c
/* Synchronize follow camera target yaw with current yaw and exit locked mode. */
#include <psz_action_ui.h>

void FollowCamera_UnlockYaw(FollowCamera *cam)
{
    cam->target_yaw = cam->curr_yaw;
    cam->lock_mode = CAMERA_LOCK_MODE_OFF;
}
