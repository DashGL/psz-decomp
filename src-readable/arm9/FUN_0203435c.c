// FUN_0203435c - readable. matched: src/arm9/FUN_0203435c.c
/* Destroy a stage area controller's child slots and buffers, clean base state, and free the object. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

StageAreaCtrlCppV5 *StageAreaCtrl_DeleteV5(StageAreaCtrlCppV5 *ctrl)
{
    s32 slot_idx;

    STAGE_V5_ASSIGN_VTABLE(ctrl->vtable, g_StageAreaCtrlVtableV5);
    for (slot_idx = 0; slot_idx < STAGE_AREA_CHILD_SLOTS; slot_idx++)
        STAGE_V5_CPP_DELETE_SLOT(ctrl->slots, slot_idx);
    EnemyPool_ClearAllV5();
    StageAreaCtrl_FreeBuffersV5(ctrl);
    g_StageAreaSlotsGlobalV5[4] = 0;
    StageAreaCtrl_ReleaseTailV5(ctrl->tail);
    StageAreaCtrl_BaseDtorV5(ctrl);
    psz_delete(ctrl);
    return ctrl;
}

#ifdef __cplusplus
}
#endif
