// FUN_020c691c - readable. matched: src/arm9/FUN_020c691c.c
/* Reset the active flags of all three camera slots and clear four manager state words. */
#include "psz_upper_v2.h"

void UpperCam_InitState(UpperCamManager *cam_mgr)
{
    UpperCamSlot *slot = cam_mgr->slots;
    do {
        slot->active_flag = 0;
        slot++;
    } while (slot < cam_mgr->slots + UPPER_CAM_RECORD_COUNT);
    cam_mgr->state_a = 0;
    cam_mgr->mode = 0;
    cam_mgr->state_c = 0;
    cam_mgr->state_d = 0;
}
