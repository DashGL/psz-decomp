// FUN_020547b0 - readable. matched: src/arm9/FUN_020547b0.c
/* End parent MP communication after checking wireless state and active MP flag. */
#include "psz_nitro_arm_v3.h"

s32 WM_EndParent(WMCallbackFunc callback)
{
    WMArm9Buf *wm_buf = WM_GetSystemWork();
    s32 err_code = WMi_CheckStateEx(2, WM_STATE_PARENT, WM_STATE_MP_PARENT);
    if (err_code)
        return err_code;
    DC_InvalidateRange(&wm_buf->status->mp_flag, 4);
    if (!wm_buf->status->mp_flag)
        return WM_ERRCODE_ILLEGAL_STATE;
    WMi_SetCallbackTable(WM_APIID_END_PARENT, N3_PTR(callback));
    err_code = WMi_SendCommand(WM_APIID_END_PARENT, 0);
    if (!err_code)
        return WM_ERRCODE_OPERATING;
    return err_code;
}
