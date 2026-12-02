// FUN_02071078 - readable. matched: src/arm9/FUN_02071078.c
/* Set the follow camera target yaw and clear its transition state word. */
#include <psz_action_ui.h>

void FollowCamera_SetTargetYawReset(FollowCamera *cam, u32 yaw)
{
    cam->target_yaw = yaw;
    cam->transition.flags = 0;
}
