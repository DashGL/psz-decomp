// FUN_0207137c - readable. matched: src/arm9/FUN_0207137c.c
//
// Updates the field camera's yaw tracking state machine, interpolating toward
// target yaw during recenter/lock-on states or smoothly following reference
// yaw while respecting manual camera pad overrides.

#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldCamera_UpdateYaw(FcFieldCamera *cam)
{
    FC_CameraBaseUpdate(cam);
    switch (cam->state) {
    case 1: {
        if (cam->timer > 10 && !(cam->flags & 2)) {
            if (!FC_PadIsHeld(512)) {
                if (FC_PadIsHeld(16) || FC_PadIsHeld(32) || FC_PadIsHeld(64) ||
                    FC_PadIsHeld(128) || FC_PadIsHeld(1024))
                    cam->cancel_orbit();
            } else if (FC_PadIsHeld(1024))
                cam->cancel_orbit();
        }
        int delta = FC_AS_INT(cam->target_yaw) - FC_AS_INT(cam->yaw);
        if (delta > 32768)
            delta = -(65536 - delta);
        else if (delta < -32768)
            delta += 65536;
        if (delta > 256 || delta < -256) {
            cam->yaw += delta >> 3;
            FC_VOL_TOUCH_U16(cam->yaw);
        } else {
            cam->yaw = cam->target_yaw;
            cam->state = 0;
        }
        cam->timer++;
        break;
    }
    case 0:
        if (!(cam->flags & 2)) {
            if (!FC_PadIsHeld(256) && !FC_PadIsHeld(512)) {
                if (cam->flags & 1) {
                    int delta;
                    int target = cam->ref_yaw + 32768;
                    delta = target - FC_AS_INT(cam->yaw);
                    if (delta > 32768)
                        delta = -(65536 - delta);
                    else if (delta < -32768)
                        delta += 65536;
                    if (FC_AS_U16(delta) != 32768) {
                        int max_step = cam->limit;
                        if (delta > max_step)
                            cam->yaw += (FC_AS_UINT(max_step) << 15) >> 16;
                        else if (delta < -max_step)
                            cam->yaw -= (FC_AS_UINT(max_step) << 15) >> 16;
                        else
                            cam->yaw = target;
                    }
                }
            } else if (!FC_PadIsHeld(1024) && FC_PadIsHeld(512)) {
                int delta = FC_AS_INT(cam->target_yaw) - FC_AS_INT(cam->yaw);
                if (delta > 32768)
                    delta = -(65536 - delta);
                else if (delta < -32768)
                    delta += 65536;
                if (delta > 256 || delta < -256) {
                    cam->yaw += delta >> 3;
                    FC_VOL_TOUCH_U16(cam->yaw);
                } else
                    cam->yaw = cam->target_yaw;
            }
        }
        cam->timer = 0;
        break;
    default:
        cam->timer = 0;
        break;
    }
    cam->post_update();
}

#ifdef __cplusplus
}
#endif
