// FUN_02071090 - readable. matched: src/arm9/FUN_02071090.c
/* Set the follow camera maximum radial distance parameter. */
#include <psz_action_ui.h>

void FollowCamera_SetMaxDist(FollowCamera *cam, fx32 max_radius)
{
    cam->max_dist = max_radius;
}
