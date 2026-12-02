// FUN_020842dc - readable. matched: src/arm9/FUN_020842dc.c
/* Construct an area camera with default elevated offset, zero target, and initial commit. */
#include <psz_gameplay_v5.h>

AreaCamera *AreaCam_Ctor(AreaCamera *cam)
{
    CameraBase_Ctor(cam);
    cam->vtable = g_AreaCamVtable;
    cam->cam_state = 0;
    cam->preset_mode = 0;
    cam->preset_offset.x = 0;
    cam->preset_offset.y = 16384;
    cam->preset_offset.z = 40960;
    cam->preset_target.x = 0;
    cam->preset_target.y = 0;
    cam->preset_target.z = 0;
    cam->eye.x = cam->preset_offset.x;
    cam->eye.y = cam->preset_offset.y;
    cam->eye.z = cam->preset_offset.z;
    cam->target.x = cam->preset_target.x;
    cam->target.y = cam->preset_target.y;
    cam->target.z = cam->preset_target.z;
    AreaCam_CommitTransform(cam);
    return cam;
}
