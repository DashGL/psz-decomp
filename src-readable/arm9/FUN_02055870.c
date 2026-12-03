// FUN_02055870 - readable. matched: src/arm9/FUN_02055870.c
/* Allow or disallow child connections while Wireless Manager is in PARENT or MP_PARENT state. */
#include "psz_nitro_arm_v4.h"

s32 WM_SetEntry(void *callback, u32 enabled)
{
    s32 err_code = WMi_CheckStateEx(2, WM_STATE_PARENT, WM_STATE_MP_PARENT);
    if (err_code)
        return err_code;
    WMi_SetCallbackTable(WM_APIID_SET_ENTRY, callback);
    err_code = WMi_SendCommand(WM_APIID_SET_ENTRY, 1, enabled);
    return err_code ? err_code : WM_ERRCODE_OPERATING;
}
