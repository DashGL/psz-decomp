// FUN_0207189c - readable. matched: src/arm9/FUN_0207189c.c
/* Reset both lock mode and transition state on a follow camera controller. */
#include <psz_action_ui.h>

void FollowCamera_ResetLockAndState(FollowCamera *cam)
{
    cam->lock_mode = CAMERA_LOCK_MODE_OFF;
    cam->transition.flags = 0;
}
