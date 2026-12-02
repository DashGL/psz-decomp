// FUN_02088adc - readable. matched: src/arm9/FUN_02088adc.c
/* Query whether the selected embedded stage trigger channel (0=primary, 1=secondary, 2=tertiary) is active. */
#include <psz_net_ext.h>

s32 StageTriggerObj_IsModeActive(StageTriggerObj *trigger_obj, s32 channel_mode)
{
    if (channel_mode == 0) {
        if (StageTrigger_IsActive(trigger_obj->trigger_primary))
            return 1;
    } else if (channel_mode == 1) {
        if (StageTrigger_IsActive(trigger_obj->trigger_secondary))
            return 1;
    } else if (channel_mode == 2) {
        if (StageTrigger_IsActive(trigger_obj->trigger_tertiary))
            return 1;
    }
    return 0;
}
