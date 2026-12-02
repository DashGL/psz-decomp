// FUN_0209fce8 - readable. matched: src/arm9/FUN_0209fce8.c
/* Arm the stage sensor's latch trigger once and record its latched state. */
#include <psz_ui_v3.h>

void StageSensorObj_LatchTrigger(StageSensorObj *sensor)
{
    if (sensor->latched == STAGE_SENSOR_LATCH_OFF) {
        StageChildTrigger_Arm(sensor->latch_trigger, STAGE_SENSOR_LATCH_ON, 0);
        sensor->latched = STAGE_SENSOR_LATCH_ON;
    }
}
