// FUN_02088b54 - readable. matched: src/arm9/FUN_02088b54.c
/* Arm the secondary embedded trigger in state 1 when the object is active and the trigger is idle. */
#include <psz_net_ext.h>

void StageTriggerObj_ArmSecondary(StageTriggerObj *trigger_obj)
{
    if (trigger_obj->active_state == 1 && !StageTrigger_IsActive(trigger_obj->trigger_secondary))
        StageChildTrigger_Arm(trigger_obj->trigger_secondary, 1, 0);
}
