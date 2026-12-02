// FUN_0207f9d0 - readable. matched: src/arm9/FUN_0207f9d0.c
/* Allocate and construct a 76-byte StageTriggerObj from source_arg. */
#include <psz_status.h>

StageTriggerObj *StageTrigger_Create(void *source_arg)
{
    StageTriggerObj *trigger = psz_new(STAGE_TRIGGER_OBJ_BYTES);

    if (trigger)
        trigger = StageTrigger_Ctor(trigger, source_arg);
    return trigger;
}
