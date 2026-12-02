// FUN_02088b18 - readable. matched: src/arm9/FUN_02088b18.c
/* Play the trigger activation sound effect when unmuted and clear the trigger state flags on mode 0. */
#include <psz_ui_v4.h>

void StageTriggerObj_ResetOnTrigger(StageTriggerObj *obj, s32 trigger_mode)
{
    if (trigger_mode == 0) {
        if (!StageSfx_IsMuted()) {
            VecFx32 sfx_pos = obj->pos;

            StageSfx_PlayAtPos(STAGE_TRIGGER_SFX_GROUP, STAGE_TRIGGER_SFX_ID, &sfx_pos);
        }
        obj->flag_a = 0;
        obj->flag_b = 0;
    }
}
