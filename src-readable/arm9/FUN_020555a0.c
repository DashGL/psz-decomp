// FUN_020555a0 - readable. matched: src/arm9/FUN_020555a0.c
/* Configure wireless WEP encryption mode and flush the 80-byte key table to main memory. */
#include "psz_nitro_arm_v3.h"

s32 WM_SetWEPKey(WMCallbackFunc callback, u32 wep_mode, const void *wep_key)
{
    s32 err_code = WMi_CheckIdle();
    if (err_code)
        return err_code;
    if (wep_mode > WM_WEP_MODE_MAX)
        return WM_ERRCODE_INVALID_PARAM;
    if (wep_mode) {
        if (!wep_key)
            return WM_ERRCODE_INVALID_PARAM;
        DC_StoreRange(wep_key, WM_WEP_KEY_SIZE);
    }
    WMi_SetCallbackTable(WM_APIID_SET_WEPKEY, N3_PTR(callback));
    err_code = WMi_SendCommand(WM_APIID_SET_WEPKEY, 2, wep_mode, wep_key);
    if (!err_code)
        return WM_ERRCODE_OPERATING;
    return err_code;
}
