// FUN_02055614 - readable. matched: src/arm9/FUN_02055614.c
/* Configure the Wireless Manager WEP encryption mode, key index, and 80-byte key table. */
#include "psz_nitro_arm_v5.h"

s32 WM_SetWEPKeyEx(void *callback, u32 wep_mode, u32 wep_key_id, void *wep_key)
{
    s32 err_code = WMi_CheckIdle();
    if (err_code)
        return err_code;
    if (wep_mode > WM_WEP_MAX_MODE)
        return WM_ERRCODE_INVALID_PARAM;
    if (wep_mode) {
        if (!wep_key)
            return WM_ERRCODE_INVALID_PARAM;
        DC_StoreRange(wep_key, WM_WEP_KEY_BYTES);
    }
    WMi_SetCallbackTable(WM_APIID_SET_WEPKEY_EX, callback);
    err_code = WMi_SendCommand(WM_APIID_SET_WEPKEY_EX, 3, wep_mode, wep_key, wep_key_id);
    if (!err_code)
        return WM_ERRCODE_OPERATING;
    return err_code;
}
