// FUN_02084064 - readable. matched: src/arm9/FUN_02084064.c
/* Reset an area camera's look-at focus point to its target position and restore unit up vector. */
#include <psz_gameplay_v4.h>

void AreaCam_ResetFocusAndUp(AreaCamObj *cam)
{
    AreaCamUpVec *up_vec;

    Gp4_Vec3Assign(&cam->look_at, &cam->target_pos);
    cam->look_at.y = AREA_CAM_DEFAULT_FOCUS_Y;
    up_vec = &cam->up_vec;
    up_vec->x = 0;
    up_vec->y = AREA_CAM_UP_Y_UNIT;
    up_vec->z = 0;
    up_vec->roll = 0;
}
