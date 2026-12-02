// FUN_0209fe60 - readable. matched: src/arm9/FUN_0209fe60.c
/* Destroy a stage trap-gate object, running cleanup, releasing its sub-objects, and freeing heap memory. */
#include <psz_ui_v5.h>

StageTrapGateObj *StageTrapGateObj_Delete(StageTrapGateObj *gate)
{
    gate->vtable = g_StageTrapGateVtable;
    gate->sub_vtable = g_StageTrapGateSubVtable;
    StageTrapGate_OnCleanup();
    StageAnim_Release(gate->anim_c);
    StageAnim_Release(gate->anim_b);
    StageAnim_Release(gate->anim_a);
    StageSubObj_Dtor(&gate->sub_vtable);
    StageObj_Dtor(gate);
    psz_delete(gate);
    return gate;
}
