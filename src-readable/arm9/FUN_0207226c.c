// FUN_0207226c - readable. matched: src/arm9/FUN_0207226c.c
/* Invoke virtual reset slot 30 on a follow camera controller. */
#include <psz_action_ui.h>

void FollowCamera_DispatchReset(FollowCamera *cam)
{
    FollowCameraVFunc *vtable = cam->vtable;

    vtable[CAMERA_VTABLE_RESET_SLOT](cam);
}
