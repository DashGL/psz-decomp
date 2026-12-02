// FUN_020708cc - readable. matched: src/arm9/FUN_020708cc.c
/* Store the camera transition option and spawn a CallbackFx to execute the follow-cam transition. */
#include <psz_gameplay_v3.h>

CallbackFxObj *FollowCam_ScheduleTransition(FollowCamObj *cam, u32 option)
{
    cam->transition_opt = option;
    return CallbackFx_Create(FOLLOW_CAM_FX_MODE_DEFAULT, Gp3_FollowCamOnTransition, cam, option);
}
