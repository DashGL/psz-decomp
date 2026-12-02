// FUN_02070fb4 - readable. matched: src/arm9/FUN_02070fb4.c
/* Synchronize field camera eye/target coordinates and apply a base yaw offset. */
#include <psz_gameplay_v4.h>

void FieldCam_SetTargetPosAndYaw(FieldCamCtrl *cam, u32 angle, u32 pos_x, u32 pos_y, u32 pos_z)
{
    cam->target_x = pos_x;
    cam->eye_x = pos_x;
    cam->target_y = pos_y;
    cam->target_z = pos_z;
    cam->eye_z = pos_z;
    cam->yaw = angle + cam->yaw_offset;
}
