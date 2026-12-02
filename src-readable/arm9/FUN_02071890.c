// FUN_02071890 - readable. matched: src/arm9/FUN_02071890.c
/* Set the active flag bit on a follow camera controller. */
#include <psz_action_ui.h>

void FollowCamera_SetActiveFlag(FollowCamera *cam)
{
    cam->active_flags |= CAMERA_FLAG_ACTIVE_BIT;
}
