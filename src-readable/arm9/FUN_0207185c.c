// FUN_0207185c - readable. matched: src/arm9/FUN_0207185c.c
/* Deleting destructor for the base area camera controller. */
#include <psz_action_ui.h>

FollowCamera *AreaCamera_Delete(FollowCamera *cam)
{
    AreaCamera_ReleaseBase(cam);
    psz_delete(cam);
    return cam;
}
