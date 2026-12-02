// FUN_02071088 - readable. matched: src/arm9/FUN_02071088.c
/* Set the follow camera target yaw angle. */
#include <psz_action_ui.h>

void FollowCamera_SetTargetYaw(FollowCamera *cam, u32 yaw)
{
    cam->target_yaw = yaw;
}
