// FUN_02053d84 - readable. matched: src/arm9/FUN_02053d84.c
/* Reset Wireless Manager back to IDLE by dispatching the asynchronous RESET command. */
#include "psz_nitro_arm_v4.h"

s32 WM_Reset(void *callback)
{
    s32 err_code = WMi_CheckIdle();
    if (err_code)
        return err_code;
    WMi_SetCallbackTable(WM_APIID_RESET, callback);
    err_code = WMi_SendCommand(WM_APIID_RESET, 0);
    return err_code ? err_code : WM_ERRCODE_OPERATING;
}
