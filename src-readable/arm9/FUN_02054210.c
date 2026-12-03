// FUN_02054210 - readable. matched: src/arm9/FUN_02054210.c
/* Stop an active Wireless Manager scan and return to IDLE via the END_SCAN command. */
#include "psz_nitro_arm_v4.h"

s32 WM_EndScan(void *callback)
{
    s32 err_code = WMi_CheckStateEx(1, WM_STATE_SCAN);
    if (err_code)
        return err_code;
    WMi_SetCallbackTable(WM_APIID_END_SCAN, callback);
    err_code = WMi_SendCommand(WM_APIID_END_SCAN, 0);
    if (!err_code)
        err_code = WM_ERRCODE_OPERATING;
    return err_code;
}
