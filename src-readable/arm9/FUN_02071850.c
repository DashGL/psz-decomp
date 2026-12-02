// FUN_02071850 - readable. matched: src/arm9/FUN_02071850.c
/* Non-deleting destructor for the base area camera controller. */
#include <psz_action_ui.h>

FollowCamera *AreaCamera_Dtor(FollowCamera *cam)
{
    AreaCamera_ReleaseBase(cam);
    return cam;
}
