// FUN_0207187c - readable. matched: src/arm9/FUN_0207187c.c
/* Clear the follow camera secondary tracking parameter. */
#include <psz_action_ui.h>

void FollowCamera_ClearTrackOverride(FollowCamera *cam)
{
    cam->track_param_b = 0;
}
