// FUN_020a03ac - readable. matched: src/arm9/FUN_020a03ac.c
/* Construct a floating stage beacon object, initialize its effect controller, and lift its FX anchor. */
#include <psz_ui_v6.h>

StageBeaconObj *StageFloatBeacon_Ctor(StageBeaconObj *beacon, void *source)
{
    u8 obj_guid[12];
    s32 fx_offset[3];
    u8 fx_cfg[4];

    UiV6_StageObjBaseCtor(beacon, source, STAGE_BEACON_TYPE_ID);
    beacon->vtable = &g_StageBeaconVtable;
    beacon->object_id = beacon->desc->object_id;
    beacon->state_val = 0;
    UiV6_StageObjGetGuid(obj_guid, beacon);
    UiV6_StageFxCtrlInit(beacon->fx_ctrl, obj_guid, beacon->desc->param_val);
    beacon->fx_angle = 0;
    beacon->fx_pos = beacon->base_pos;
    fx_offset[0] = 0;
    fx_offset[1] = STAGE_BEACON_FX_OFFSET_Y;
    fx_offset[2] = 0;
    UiV6_StageFxCtrlSetOffset(beacon->fx_ctrl, fx_offset, 1);
    fx_cfg[0] = 2;
    fx_cfg[1] = 1;
    UiV6_StageFxCtrlAttach(beacon->fx_ctrl, UiV6_StageObjGetId(beacon), fx_cfg);
    UiV6_StageFxCtrlSetParam(beacon->fx_ctrl, STAGE_BEACON_FX_PARAM);
    beacon->fx_pos.y += STAGE_BEACON_POS_LIFT_Y;
    return beacon;
}
