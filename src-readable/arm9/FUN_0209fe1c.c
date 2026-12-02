// FUN_0209fe1c - readable. matched: src/arm9/FUN_0209fe1c.c
/* Destruct a stage trap-gate object, running cleanup and releasing its three animation tracks and base objects. */
#include <psz_ui_v5.h>

StageTrapGateObj *StageTrapGateObj_Dtor(StageTrapGateObj *gate)
{
    gate->vtable = g_StageTrapGateVtable;
    gate->sub_vtable = g_StageTrapGateSubVtable;
    StageTrapGate_OnCleanup();
    StageAnim_Release(gate->anim_c);
    StageAnim_Release(gate->anim_b);
    StageAnim_Release(gate->anim_a);
    StageSubObj_Dtor(&gate->sub_vtable);
    StageObj_Dtor(gate);
    return gate;
}
