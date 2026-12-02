// FUN_02071884 - readable. matched: src/arm9/FUN_02071884.c
/* Clear the active flag bit on a follow camera controller. */
#include <psz_action_ui.h>

void FollowCamera_ClearActiveFlag(FollowCamera *cam)
{
    cam->active_flags &= ~CAMERA_FLAG_ACTIVE_BIT;
}
