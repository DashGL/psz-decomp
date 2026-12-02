// FUN_020a3a58 - readable. matched: src/arm9/FUN_020a3a58.c
/* Update a stage door's mode, playing open/close SFX when unmuted and arming its trigger on mode 2. */
#include <psz_hud_sys.h>

void StageDoorObj_SetMode(StageDoorObj *door_obj, int mode)
{
    if (StageSfx_IsMuted() == 0) {
        if (mode == 0) {
            VecFx32 sfx_pos = door_obj->position;
            StageSfx_PlayAtPos(STAGE_DOOR_SFX_GROUP, STAGE_DOOR_SFX_OPEN, &sfx_pos);
        } else if (mode == 1) {
            VecFx32 sfx_pos = door_obj->position;
            StageSfx_PlayAtPos(STAGE_DOOR_SFX_GROUP, STAGE_DOOR_SFX_CLOSE, &sfx_pos);
        }
    }
    if (mode == 0)
        door_obj->open_state = 0;
    else if (mode && mode == 2) {
        if (StageChildTrigger_IsActive(&door_obj->trigger) == 0)
            StageChildTrigger_Arm(&door_obj->trigger, 1, 0);
    }
}
