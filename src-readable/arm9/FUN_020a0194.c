// FUN_020a0194 - readable. matched: src/arm9/FUN_020a0194.c
/* Reset the stage door angle according to global stage SFX mute state when mode is zero. */
#include <psz_ui_v2.h>

void StageDoorObj_ResetAngle(StageDoorObj *door, s32 reset_mode)
{
    if (reset_mode == 0) {
        if (!StageSfx_IsMuted())
            door->open_angle = STAGE_DOOR_ANGLE_MUTED;
        else
            door->open_angle = STAGE_DOOR_ANGLE_OPEN;
    }
}
