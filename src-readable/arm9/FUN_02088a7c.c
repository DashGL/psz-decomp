// FUN_02088a7c - readable. matched: src/arm9/FUN_02088a7c.c
/* Tear down a stage trigger object's animation slots, sub-object, and base stage object. */
#include <psz_ui_v4.h>

StageTriggerObj *StageTriggerObj_Dtor(StageTriggerObj *obj)
{
    StageAnim_Release(obj->anim_slot_c);
    StageAnim_Release(obj->anim_slot_b);
    StageAnim_Release(obj->anim_slot_a);
    StageTriggerSub_Dtor(&obj->sub_vtable);
    StageObj_Dtor(obj);
    return obj;
}
