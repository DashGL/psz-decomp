// FUN_0207fa48 - readable. matched: src/arm9/FUN_0207fa48.c
/* Run the StageTriggerObj sub-object and base destructors without freeing memory. */
#include <psz_status.h>

StageTriggerObj *StageTrigger_Dtor(StageTriggerObj *trigger)
{
    StageSubObj_Dtor(&trigger->sub_vtable);
    StageObjBase_Dtor(trigger);
    return trigger;
}
