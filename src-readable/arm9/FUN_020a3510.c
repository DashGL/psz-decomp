// FUN_020a3510 - readable. matched: src/arm9/FUN_020a3510.c
/* Destroy all multi-slot stage switch members and bases, then release the allocation. */
#include <psz_ui_v2.h>

StageMultiSwitch *StageMultiSwitch_Delete(StageMultiSwitch *multi_sw)
{
    StageObjChild_Dtor(&multi_sw->slots[3]);
    StageObjChild_Dtor(&multi_sw->slots[2]);
    StageObjChild_Dtor(&multi_sw->slots[1]);
    StageObjChild_Dtor(&multi_sw->slots[0]);
    FieldZoneShape_Dtor(multi_sw->zone_shape);
    StageSwitchBase_Dtor(multi_sw->res_base);
    StageObjBase_Dtor(multi_sw);
    psz_delete(multi_sw);
    return multi_sw;
}
