// FUN_0209f748 - readable. matched: src/arm9/FUN_0209f748.c
/* Destroy a stage lock-gate object, releasing its effect handle and sub-objects and freeing heap memory. */
#include <psz_ui_v5.h>

StageLockGateObj *StageLockGateObj_Delete(StageLockGateObj *gate)
{
    gate->vtable = g_StageLockGateVtable;
    gate->sub_vtable = g_StageLockGateSubVtable;
    if (gate->effect_handle) {
        StageEffectHandle_Release(gate->effect_handle);
        gate->effect_handle = 0;
    }
    StageAnim_Release(gate->anim_c);
    StageAnim_Release(gate->anim_b);
    StageAnim_Release(gate->anim_a);
    StageSubObj_Dtor(&gate->sub_vtable);
    StageObj_Dtor(gate);
    psz_delete(gate);
    return gate;
}
