// FUN_0207f9e8 - readable. matched: src/arm9/FUN_0207f9e8.c
/* Construct a StageTriggerObj, install its vtables, and set its world position. */
#include <psz_status.h>

StageTriggerObj *StageTrigger_Ctor(StageTriggerObj *trigger, void *source_arg)
{
    VecFx32 spawn_pos;

    StageObjBase_Ctor(trigger, source_arg, STAGE_TRIGGER_BASE_KIND);
    StageSubObj_Ctor(&trigger->sub_vtable, StageObjBase_GetOwner(trigger),
                     STAGE_TRIGGER_SUB_KIND);
    trigger->vtable = g_StageTriggerVtable;
    trigger->sub_vtable = g_StageTriggerSubVtable;
    trigger->meta = trigger->source->meta;
    trigger->ready = 0;
    StagePosTable_Lookup(&spawn_pos, trigger->meta->pos_id);
    StageObjBase_SetPos(trigger, &spawn_pos);
    trigger->state_flags = 0;
    trigger->trigger_mask = STAGE_TRIGGER_MASK_INIT;
    return trigger;
}
