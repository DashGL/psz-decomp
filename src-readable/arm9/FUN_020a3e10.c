// FUN_020a3e10 - readable. matched: src/arm9/FUN_020a3e10.c
/* Destroy the five gate switch child slots, zone shape, switch base, and stage base. */
#include <psz_ui_v2.h>

StageGateSwitch *StageGateSwitch_Dtor(StageGateSwitch *gate_sw)
{
    StageObjChild_Dtor(&gate_sw->slots[4]);
    StageObjChild_Dtor(&gate_sw->slots[3]);
    StageObjChild_Dtor(&gate_sw->slots[2]);
    StageObjChild_Dtor(&gate_sw->slots[1]);
    StageObjChild_Dtor(&gate_sw->slots[0]);
    FieldZoneShape_Dtor(gate_sw->zone_shape);
    StageSwitchBase_Dtor(gate_sw->res_base);
    StageObjBase_Dtor(gate_sw);
    return gate_sw;
}
