// FUN_02070870 - readable. matched: src/arm9/FUN_02070870.c
/* Compute the follow camera's yaw toward a target vector and snap both target and current yaw. */
#include <psz_gameplay_v3.h>

u32 FollowCam_SnapTargetYaw(FollowCamObj *cam, void *target_vec)
{
    u32 target_angle = Gp3_FollowCamCalcYaw(cam, target_vec);
    cam->target_yaw = target_angle;
    cam->curr_yaw = cam->target_yaw;
    return target_angle;
}
