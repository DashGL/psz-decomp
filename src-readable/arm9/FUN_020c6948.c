// FUN_020c6948 - readable. matched: src/arm9/FUN_020c6948.c
/* Invoke the camera manager's mode-1 update routine when mode is set to 1. */
#include "psz_upper_v2.h"

void UpperCam_UpdateIfMode1(UpperCamManager *cam_mgr)
{
    s32 cur_mode = cam_mgr->mode;
    if (!cur_mode)
        return;
    if (cur_mode == 1)
        UpperCam_RunMode1(cam_mgr);
}
