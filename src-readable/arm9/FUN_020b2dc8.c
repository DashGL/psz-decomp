// FUN_020b2dc8 - readable. matched: src/arm9/FUN_020b2dc8.c
/* Tear down a stage barrier object, unregister its collision and category handles, and free the memory. */
#include <psz_ui_v6.h>

StageBarrierObj *StageBarrierObj_Delete(StageBarrierObj *barrier)
{
    void *col_mgr;

    barrier->vtable = g_StageBarrierVtMain;
    barrier->sub_vtable = g_StageBarrierVtSub;
    col_mgr = UiV6_StageColMgrGet();
    if (col_mgr)
        UiV6_StageColRemove(col_mgr, barrier->col_handle);
    UiV6_StageBarrierUnregCategory(barrier->desc->category_id);
    UiV6_StageObjBaseDtor(barrier);
    psz_delete(barrier);
    return barrier;
}
