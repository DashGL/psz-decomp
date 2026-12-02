// FUN_02040600 - readable. matched: src/arm9/FUN_02040600.c
/* Set a stage camera track's focus coordinates and opposite-facing yaw angle. */
#include <psz_stage_v2.h>

void StageCamTrack_SetFocus(StageCamTrack *cam, u32 base_yaw, u32 fx_x, u32 fx_y, u32 fx_z)
{
    cam->focus_x = fx_x;
    cam->focus_y = fx_y;
    cam->focus_z = fx_z;
    cam->yaw = base_yaw + STAGE_CAM_YAW_FLIP;
}
