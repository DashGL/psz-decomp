// FUN_02054250 - readable. matched: src/arm9/FUN_02054250.c
/* Initiate a Wireless Manager connection to a parent BSS from IDLE state. */
#include "psz_nitro_arm_v5.h"

s32 WM_StartConnectEx(void *callback, u16 *bss_desc, const void *ssid, s32 power_save, u16 auth_mode)
{
    WMConnectCmd connect_cmd;
    s32 err_code = WMi_CheckStateEx(1, WM_STATE_IDLE);
    WMArm9Work *arm9_work;
    if (err_code)
        return err_code;
    if (!bss_desc)
        return WM_ERRCODE_INVALID_PARAM;
    DC_StoreRange(bss_desc, *bss_desc << 1);
    arm9_work = WM_GetSystemWork();
    arm9_work->mp_ready_bitmap = 0;
    arm9_work->connected_aid_bitmap = 0;
    WMi_SetCallbackTable(WM_APIID_START_CONNECT, callback);
    connect_cmd.api_id = WM_APIID_START_CONNECT;
    connect_cmd.bss_desc = bss_desc;
    if (ssid)
        MI_CpuCopy8(ssid, connect_cmd.ssid, WM_SSID_BYTES);
    else
        MI_CpuFill8(connect_cmd.ssid, 0, WM_SSID_BYTES);
    connect_cmd.power_save = power_save;
    connect_cmd.auth_mode = auth_mode;
    err_code = WMi_SendCommandDirect(&connect_cmd, sizeof(connect_cmd));
    if (!err_code)
        err_code = WM_ERRCODE_OPERATING;
    return err_code;
}
