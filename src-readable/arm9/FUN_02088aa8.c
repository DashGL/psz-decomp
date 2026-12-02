// FUN_02088aa8 - readable. matched: src/arm9/FUN_02088aa8.c
/* Destroy a stage trigger object, releasing its animations, sub-object, base object, and heap block. */
#include <psz_ui_v4.h>

StageTriggerObj *StageTriggerObj_Delete(StageTriggerObj *obj)
{
    StageAnim_Release(obj->anim_slot_c);
    StageAnim_Release(obj->anim_slot_b);
    StageAnim_Release(obj->anim_slot_a);
    StageTriggerSub_Dtor(&obj->sub_vtable);
    StageObj_Dtor(obj);
    psz_delete(obj);
    return obj;
}
