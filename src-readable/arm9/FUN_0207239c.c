// FUN_0207239c - readable. matched: src/arm9/FUN_0207239c.c
/* Non-deleting destructor for the field camera controller. */
#include <psz_action_ui.h>

FollowCamera *FieldCamera_Dtor(FollowCamera *cam)
{
    AreaCamera_ReleaseBase(cam);
    return cam;
}
