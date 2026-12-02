// FUN_0209fd38 - readable. matched: src/arm9/FUN_0209fd38.c
/* Allocate and construct a stage trap-gate object from its spawn descriptor. */
#include <psz_ui_v5.h>

StageTrapGateObj *StageTrapGateObj_Create(void *spawn_desc)
{
    StageTrapGateObj *gate = psz_new(STAGE_TRAP_GATE_ALLOC_BYTES);

    if (gate)
        gate = StageTrapGateObj_Ctor(gate, spawn_desc);
    return gate;
}
