// FUN_02053cd4 - readable. matched: src/arm9/FUN_02053cd4.c
/* Power off wireless hardware from IDLE to STOP by dispatching the POWER_OFF command. */
#include "psz_nitro_arm_v4.h"

s32 WM_PowerOff(void *callback)
{
    s32 err_code = WMi_CheckStateEx(1, WM_STATE_IDLE);
    if (err_code)
        return err_code;
    WMi_SetCallbackTable(WM_APIID_POWER_OFF, callback);
    err_code = WMi_SendCommand(WM_APIID_POWER_OFF, 0);
    if (!err_code)
        err_code = WM_ERRCODE_OPERATING;
    return err_code;
}
