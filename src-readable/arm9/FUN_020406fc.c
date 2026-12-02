// FUN_020406fc - readable. matched: src/arm9/FUN_020406fc.c
/* Adjust unlocked stage camera yaw in fixed steps while L or R buttons are held. */
#include <psz_stage_v2.h>

void StageCamTrack_StepManualYaw(StageCamTrack *cam)
{
    if (!(cam->flags & STAGE_CAM_LOCK_MANUAL_BIT)) {
        if (InputPad_IsHeld(STAGE_INPUT_KEY_L))
            cam->yaw += STAGE_CAM_YAW_STEP;
        if (InputPad_IsHeld(STAGE_INPUT_KEY_R))
            cam->yaw -= STAGE_CAM_YAW_STEP;
    }
}
