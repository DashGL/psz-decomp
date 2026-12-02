// FUN_0209fd04 - readable. matched: src/arm9/FUN_0209fd04.c
/* Disarm an auto-releasing stage sensor when its hold trigger is no longer active. */
#include <psz_ui_v3.h>

void StageSensorObj_ReleaseIfIdle(StageSensorObj *sensor)
{
    if (sensor->latched && sensor->sensor_data->auto_release && !StageTrigger_IsActive(sensor->hold_trigger)) {
        StageChildTrigger_Arm(sensor->latch_trigger, STAGE_SENSOR_LATCH_OFF, 0);
        sensor->latched = STAGE_SENSOR_LATCH_OFF;
    }
}
