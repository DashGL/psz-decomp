// FUN_020a3b50 - readable. matched: src/arm9/FUN_020a3b50.c
/* Allocate and construct a stage gate switch object from its spawn descriptor. */
#include <psz_ui_v2.h>

void *StageGateSwitch_Create(void *spawn_desc)
{
    void *gate_sw = psz_new(STAGE_GATE_SWITCH_BYTES);

    if (gate_sw)
        gate_sw = StageGateSwitch_Ctor(gate_sw, spawn_desc);
    return gate_sw;
}
