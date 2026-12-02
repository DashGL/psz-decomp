// FUN_020723a8 - readable. matched: src/arm9/FUN_020723a8.c
/* Deleting destructor for the field camera controller. */
#include <psz_action_ui.h>

FollowCamera *FieldCamera_Delete(FollowCamera *cam)
{
    AreaCamera_ReleaseBase(cam);
    psz_delete(cam);
    return cam;
}
