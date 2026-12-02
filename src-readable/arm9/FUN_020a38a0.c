// FUN_020a38a0 - readable. matched: src/arm9/FUN_020a38a0.c
/* Construct a stage gate trigger object, bind its dual vtables, and initialize its four sensor slots. */
#include <psz_ui_v6.h>

StageGateTriggerObj *StageGateTrigger_Ctor(StageGateTriggerObj *trigger, void *source)
{
    UiV6_StageObjBaseCtor(trigger, source, STAGE_GATE_TRIG_TYPE_ID);
    UiV6_StageGateSubCtor(&trigger->sub_vtable, UiV6_StageObjGetId(trigger), 2);
    trigger->vtable = g_StageGateTrigVtMain;
    trigger->sub_vtable = g_StageGateTrigVtSub;
    trigger->desc = *trigger->desc_ptr;
    UiV6_StageSensorInit(trigger->slot_a, trigger->desc->cond_a, 1, 1);
    UiV6_StageSensorInit(trigger->slot_b, trigger->desc->cond_b, 1, 0);
    UiV6_StageSensorInit(trigger->slot_c, trigger->desc->cond_c, 1, 1);
    UiV6_StageSensorInit(trigger->slot_d, trigger->desc->cond_d, 1, 0);
    trigger->trigger_flags = 0;
    trigger->state_a = 0;
    trigger->state_b = 1;
    return trigger;
}
