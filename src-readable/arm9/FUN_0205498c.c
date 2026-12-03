// FUN_0205498c - readable. matched: src/arm9/FUN_0205498c.c
/* Exit DCF child communication mode and return to standard CHILD state. */
#include "psz_nitro_arm_v5.h"

s32 WM_EndDCF(void *callback)
{
    WMArm9Work *arm9_work = WM_GetSystemWork();
    s32 err_code = WMi_CheckStateEx(1, WM_STATE_DCF_CHILD);
    if (err_code)
        return err_code;
    DC_InvalidateRange(&arm9_work->status->dcf_flag, 4);
    if (!arm9_work->status->dcf_flag)
        return WM_ERRCODE_ILLEGAL_STATE;
    WMi_SetCallbackTable(WM_APIID_END_DCF, callback);
    err_code = WMi_SendCommand(WM_APIID_END_DCF, 0);
    return err_code ? err_code : WM_ERRCODE_OPERATING;
}
