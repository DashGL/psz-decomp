// FUN_020a39f4 - readable. matched: src/arm9/FUN_020a39f4.c
/* Advance the relay switch active timer, disarm its trigger on expiry, and update the base object. */
#include <psz_ui_v3.h>

void StageRelaySwitch_UpdateTimer(StageRelaySwitchObj *relay)
{
    if (relay->state_mode == STAGE_RELAY_ACTIVE_STATE) {
        s32 elapsed = relay->active_frames + 1;

        relay->active_frames = elapsed;
        if (elapsed > relay->relay_data->expire_frames && StageTrigger_IsActive(relay->active_trigger))
            StageChildTrigger_Arm(relay->active_trigger, 0, 1);
    }
    StageObjBase_Update(relay);
}
