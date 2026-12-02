// FUN_02071098 - readable. matched: src/arm9/FUN_02071098.c
/* Set the pair of follow-camera tracking parameters. */
#include <psz_action_ui.h>

void FollowCamera_SetTrackParams(FollowCamera *cam, u32 first_param, u32 second_param)
{
    cam->track_param_a = first_param;
    cam->track_param_b = second_param;
}
