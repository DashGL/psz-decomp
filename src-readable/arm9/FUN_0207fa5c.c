// FUN_0207fa5c - readable. matched: src/arm9/FUN_0207fa5c.c
/* Destroy a StageTriggerObj sub-object and base, then free the object storage. */
#include <psz_status.h>

StageTriggerObj *StageTrigger_Delete(StageTriggerObj *trigger)
{
    StageSubObj_Dtor(&trigger->sub_vtable);
    StageObjBase_Dtor(trigger);
    psz_delete(trigger);
    return trigger;
}
