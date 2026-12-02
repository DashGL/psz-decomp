// FUN_020a34c8 - readable. matched: src/arm9/FUN_020a34c8.c
/* Destroy the four child slots, zone shape, switch base, and stage base in reverse order. */
#include <psz_ui_v2.h>

StageMultiSwitch *StageMultiSwitch_Dtor(StageMultiSwitch *multi_sw)
{
    StageObjChild_Dtor(&multi_sw->slots[3]);
    StageObjChild_Dtor(&multi_sw->slots[2]);
    StageObjChild_Dtor(&multi_sw->slots[1]);
    StageObjChild_Dtor(&multi_sw->slots[0]);
    FieldZoneShape_Dtor(multi_sw->zone_shape);
    StageSwitchBase_Dtor(multi_sw->res_base);
    StageObjBase_Dtor(multi_sw);
    return multi_sw;
}
