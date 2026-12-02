// FUN_020a06b0 - readable. matched: src/arm9/FUN_020a06b0.c
/* Arm a stage object's embedded child trigger when selector 0 is requested. */
#include <psz_hud_sys.h>

void StageTriggerObj_ArmPrimary(StageSingleTriggerObj *trig_obj, int selector)
{
    if (selector == 0)
        StageChildTrigger_Arm(&trig_obj->trigger_slot, 1, 0);
}
