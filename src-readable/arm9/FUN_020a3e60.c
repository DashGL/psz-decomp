// FUN_020a3e60 - readable. matched: src/arm9/FUN_020a3e60.c
/* Destroy all five child triggers, zone shape, switch base, and stage base, then free the gate switch. */
#include <psz_ui_v3.h>

StageGateSwitchObj *StageGateSwitch_Delete(StageGateSwitchObj *gate)
{
    StageObjChild_Dtor(gate->trigger_4);
    StageObjChild_Dtor(gate->trigger_3);
    StageObjChild_Dtor(gate->trigger_2);
    StageObjChild_Dtor(gate->trigger_1);
    StageObjChild_Dtor(gate->trigger_0);
    FieldZoneShape_Dtor(gate->zone_shape);
    StageSwitchBase_Dtor(gate->switch_base);
    StageObjBase_Dtor(gate);
    psz_delete(gate);
    return gate;
}
