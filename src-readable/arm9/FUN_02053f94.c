// FUN_02053f94 - readable. matched: src/arm9/FUN_02053f94.c
/* Stop Wireless Manager parent mode and return to IDLE via the END_PARENT command. */
#include "psz_nitro_arm_v4.h"

s32 WM_EndParent(void *callback)
{
    s32 err_code = WMi_CheckStateEx(1, WM_STATE_PARENT);
    if (err_code)
        return err_code;
    WMi_SetCallbackTable(WM_APIID_END_PARENT, callback);
    err_code = WMi_SendCommand(WM_APIID_END_PARENT, 0);
    if (!err_code)
        err_code = WM_ERRCODE_OPERATING;
    return err_code;
}
