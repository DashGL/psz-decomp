// FUN_02055748 - readable. matched: src/arm9/FUN_02055748.c
/* Enable or disable Wireless Manager beacon indication callbacks (mode 0 or 1). */
#include "psz_nitro_arm_v4.h"

s32 WM_SetBeaconIndication(void *callback, u32 mode)
{
    s32 err_code = WMi_CheckIdle();
    if (err_code)
        return err_code;
    if (mode && mode != 1)
        return WM_ERRCODE_INVALID_PARAM;
    WMi_SetCallbackTable(WM_APIID_SET_BEACON_IND, callback);
    err_code = WMi_SendCommand(WM_APIID_SET_BEACON_IND, 1, mode);
    return err_code ? err_code : WM_ERRCODE_OPERATING;
}
