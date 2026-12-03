// FUN_0205431c - readable. matched: src/arm9/FUN_0205431c.c
/* Disconnect a specified child AID (when parent) or the parent (aid == 0 when child). */
#include "psz_nitro_arm_v5.h"

s32 WM_Disconnect(void *callback, u32 aid)
{
    WMArm9Work *arm9_work = WM_GetSystemWork();
    s32 err_code = WMi_CheckStateEx(5, WM_STATE_PARENT, WM_STATE_MP_PARENT,
                                    WM_STATE_CHILD, WM_STATE_MP_CHILD, WM_STATE_DCF_CHILD);
    WMStatus *wm_status;
    u16 cur_state;
    if (err_code)
        return err_code;
    wm_status = arm9_work->status;
    cur_state = wm_status->state;
    if (cur_state == WM_STATE_PARENT || cur_state == WM_STATE_MP_PARENT) {
        if (aid < WM_AID_MIN || aid > WM_AID_MAX)
            return WM_ERRCODE_INVALID_PARAM;
        DC_InvalidateRange(&wm_status->mp_child_bitmap, 2);
        if (!(arm9_work->status->mp_child_bitmap & (1 << aid)))
            return WM_ERRCODE_NO_CHILD;
    } else if (aid)
        return WM_ERRCODE_INVALID_PARAM;
    WMi_SetCallbackTable(WM_APIID_DISCONNECT, callback);
    err_code = WMi_SendCommand(WM_APIID_DISCONNECT, 1, 1 << aid);
    return err_code == 0 ? WM_ERRCODE_OPERATING : err_code;
}
