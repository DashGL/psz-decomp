// FUN_02053dfc - readable. matched: src/arm9/FUN_02053dfc.c
/* Validate and submit Wireless Manager parent parameters to ARM7 from IDLE state. */
#include "psz_nitro_arm_v5.h"

s32 WM_SetParentParameter(void *callback, WMParentParam *parent_param)
{
    s32 err_code = WMi_CheckStateEx(1, WM_STATE_IDLE);
    if (err_code)
        return err_code;
    if (!parent_param)
        return WM_ERRCODE_INVALID_PARAM;
    if (parent_param->user_game_info_length && !parent_param->user_game_info)
        return WM_ERRCODE_INVALID_PARAM;
    if (parent_param->parent_max_size + (parent_param->cs_flag ? WM_PARENT_BEACON_OVERHEAD : 0) > WM_PARENT_MAX_DATA_BYTES ||
        parent_param->child_max_size + (parent_param->cs_flag ? WM_PARENT_CHILD_OVERHEAD : 0) > WM_PARENT_MAX_DATA_BYTES)
        return WM_ERRCODE_INVALID_PARAM;
    WMi_AdjustParentParam(parent_param);
    WMi_SetCallbackTable(WM_APIID_SET_P_PARAM, callback);
    DC_StoreRange(parent_param, WM_PARENT_PARAM_BYTES);
    if (parent_param->user_game_info_length)
        DC_StoreRange(parent_param->user_game_info, parent_param->user_game_info_length);
    err_code = WMi_SendCommand(WM_APIID_SET_P_PARAM, 1, parent_param);
    return err_code == 0 ? WM_ERRCODE_OPERATING : err_code;
}
