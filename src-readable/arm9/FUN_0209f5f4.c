// FUN_0209f5f4 - readable. matched: src/arm9/FUN_0209f5f4.c
/* Allocate and construct a stage lock-gate object from its spawn descriptor. */
#include <psz_ui_v5.h>

StageLockGateObj *StageLockGateObj_Create(void *spawn_desc)
{
    StageLockGateObj *gate = psz_new(STAGE_LOCK_GATE_ALLOC_BYTES);

    if (gate)
        gate = StageLockGateObj_Ctor(gate, spawn_desc);
    return gate;
}
