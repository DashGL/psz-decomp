// FUN_020b2d90 - readable. matched: src/arm9/FUN_020b2d90.c
/* Restore a stage barrier's vtables, unregister its collision handle and category, and run base dtor. */
#include <psz_ui_v6.h>

StageBarrierObj *StageBarrierObj_Dtor(StageBarrierObj *barrier)
{
    void *col_mgr;

    barrier->vtable = g_StageBarrierVtMain;
    barrier->sub_vtable = g_StageBarrierVtSub;
    col_mgr = UiV6_StageColMgrGet();
    if (col_mgr)
        UiV6_StageColRemove(col_mgr, barrier->col_handle);
    UiV6_StageBarrierUnregCategory(barrier->desc->category_id);
    UiV6_StageObjBaseDtor(barrier);
    return barrier;
}
