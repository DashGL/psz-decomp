// FUN_02088a08 - readable. matched: src/arm9/FUN_02088a08.c
/* Construct a stage trigger object, initialize its collision sub-object, and bind its three animations. */
#include <psz_ui_v4.h>

StageTriggerObj *StageTriggerObj_Ctor(StageTriggerObj *obj, void *spawn_src)
{
    StageObj_Ctor(obj, spawn_src, STAGE_TRIGGER_OBJ_TYPE);
    StageTriggerSub_Init(&obj->sub_vtable, StageObj_GetCollId(obj), STAGE_TRIGGER_SUB_MODE);
    obj->vtable = g_StageTriggerVtableMain;
    obj->sub_vtable = g_StageTriggerVtableSub;
    obj->anim_set = obj->res_holder->anim_set;
    StageAnim_Bind(obj->anim_slot_a, obj->anim_set->anim_a, 1, 1);
    StageAnim_Bind(obj->anim_slot_b, obj->anim_set->anim_b, 1, 0);
    StageAnim_Bind(obj->anim_slot_c, obj->anim_set->anim_c, 1, 1);
    obj->flag_a = 0;
    obj->flag_b = 1;
    return obj;
}
