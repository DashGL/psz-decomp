// FUN_020720e4 - readable. matched: src/arm9/FUN_020720e4.c
/* Set the follow camera's 3D focus position from explicit XYZ coordinates. */
#include <psz_action_ui.h>

void FollowCamera_SetFocusPos(FollowCamera *cam, u32 mode_unused, fx32 pos_x, fx32 pos_y, fx32 pos_z)
{
    cam->target_pos.x = pos_x;
    cam->target_pos.y = pos_y;
    cam->target_pos.z = pos_z;
}
