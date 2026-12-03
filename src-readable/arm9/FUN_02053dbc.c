// FUN_02053dbc - readable. matched: src/arm9/FUN_02053dbc.c
/* Shut down Wireless Manager from IDLE by dispatching the asynchronous END command. */
#include "psz_nitro_arm_v4.h"

s32 WM_End(void *callback)
{
    s32 err_code = WMi_CheckStateEx(1, WM_STATE_IDLE);
    if (err_code)
        return err_code;
    WMi_SetCallbackTable(WM_APIID_END, callback);
    err_code = WMi_SendCommand(WM_APIID_END, 0);
    if (!err_code)
        err_code = WM_ERRCODE_OPERATING;
    return err_code;
}
