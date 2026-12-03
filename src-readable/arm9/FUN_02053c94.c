// FUN_02053c94 - readable. matched: src/arm9/FUN_02053c94.c
/* Power on wireless hardware from STOP to IDLE by dispatching the POWER_ON command. */
#include "psz_nitro_arm_v4.h"

s32 WM_PowerOn(void *callback)
{
    s32 err_code = WMi_CheckStateEx(1, WM_STATE_STOP);
    if (err_code)
        return err_code;
    WMi_SetCallbackTable(WM_APIID_POWER_ON, callback);
    err_code = WMi_SendCommand(WM_APIID_POWER_ON, 0);
    if (!err_code)
        err_code = WM_ERRCODE_OPERATING;
    return err_code;
}
