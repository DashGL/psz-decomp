// FUN_020548c0 - readable. matched: src/arm9/FUN_020548c0.c
/* Transmit a DCF packet (up to 1508 bytes) to the specified 6-byte destination MAC address. */
#include "psz_nitro_arm_v5.h"

s32 WM_SetDCFData(void *callback, const void *mac_addr, void *send_data, u32 send_size)
{
    s32 mac_words[2];
    WMArm9Work *arm9_work = WM_GetSystemWork();
    s32 err_code = WMi_CheckStateEx(1, WM_STATE_DCF_CHILD);
    if (err_code)
        return err_code;
    DC_InvalidateRange(&arm9_work->status->dcf_flag, 4);
    if (arm9_work->status->dcf_flag == 0)
        return WM_ERRCODE_ILLEGAL_STATE;
    if (send_size > WM_DCF_MAX_DATA_SIZE)
        return WM_ERRCODE_INVALID_PARAM;
    DC_StoreRange(send_data, send_size);
    WMi_SetCallbackTable(WM_APIID_SET_DCF_DATA, callback);
    MI_CpuCopy8(mac_addr, mac_words, WM_MAC_ADDR_BYTES);
    err_code = WMi_SendCommand(WM_APIID_SET_DCF_DATA, 4, mac_words[0], mac_words[1], send_data, send_size);
    if (!err_code)
        err_code = WM_ERRCODE_OPERATING;
    return err_code;
}
