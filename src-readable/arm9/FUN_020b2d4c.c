// FUN_020b2d4c - readable. matched: src/arm9/FUN_020b2d4c.c
/* Construct a stage barrier object, bind its dual vtables, and register its category interface pointer. */
#include <psz_ui_v6.h>

StageBarrierObj *StageBarrierObj_Ctor(StageBarrierObj *barrier, void *source)
{
    void *sub_iface;

    UiV6_StageObjBaseCtor(barrier, source, STAGE_BARRIER_TYPE_ID);
    barrier->sub_vtable = g_StageBarrierBaseSubVt;
    barrier->vtable = g_StageBarrierVtMain;
    barrier->sub_vtable = g_StageBarrierVtSub;
    barrier->desc = *barrier->desc_ptr;
    barrier->col_handle = -1;
    sub_iface = barrier;
    if (barrier)
        sub_iface = &barrier->sub_vtable;
    UiV6_StageBarrierRegCategory(barrier->desc->category_id, sub_iface);
    return barrier;
}
