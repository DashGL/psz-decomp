// FUN_020712e8 - readable. matched: src/arm9/FUN_020712e8.c
/* Process manual shoulder-button camera yaw rotation or snap to default yaw when unlocked. */
#include <psz_gameplay_v4.h>

void FieldCam_UpdateManualYaw(FieldCamCtrl *cam)
{
    if (!(cam->flags & FIELD_CAM_FLAG_LOCKED)) {
        if (Gp4_InputIsKeyHeld(FIELD_CAM_KEY_MODIFIER)) {
            if (Gp4_InputIsKeyHeld(FIELD_CAM_KEY_ROT_LEFT))
                cam->yaw += FIELD_CAM_YAW_STEP;
            if (Gp4_InputIsKeyHeld(FIELD_CAM_KEY_ROT_RIGHT))
                cam->yaw -= FIELD_CAM_YAW_STEP;
        } else if (Gp4_InputIsKeyTriggered(FIELD_CAM_KEY_ROT_LEFT))
            Gp4_FieldCamSnapYaw(cam, cam->default_yaw);
    }
}
