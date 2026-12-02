// FUN_02092e00 - readable. matched: src/arm9/FUN_02092e00.c
/* Destroy a StageTriggerB object, freeing its child objects, animations, sub-objects, and heap block. */
#include <psz_ui_v4.h>

StageTriggerB *StageTriggerB_Delete(StageTriggerB *trig)
{
    u16 child_idx;
    StageDestroyable *child_obj;

    trig->vtable = g_StageTriggerBVtableMain;
    trig->sub_vtable = g_StageTriggerBVtableSub;
    if (trig->child_slots) {
        for (child_idx = 0; child_idx < STAGE_TRIGGER_CHILD_COUNT; child_idx++) {
            child_obj = trig->child_slots[child_idx].obj;
            if (child_obj) {
                StageDestroyable_DeletePtr(child_obj);
                trig->child_slots[child_idx].obj = 0;
            }
        }
        if (trig->child_slots) {
            psz_delete_buf(trig->child_slots);
            trig->child_slots = 0;
        }
    }
    StageAnim_Release(trig->anim_e);
    StageAnim_Release(trig->anim_d);
    StageAnim_Release(trig->anim_c);
    StageAnim_Release(trig->anim_b);
    StageAnim_Release(trig->anim_a);
    StageEffect_Dtor(trig->effect_ctrl);
    StageSubBase_Dtor(&trig->sub_vtable);
    StageObj_Dtor(trig);
    psz_delete(trig);
    return trig;
}
