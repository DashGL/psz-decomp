// FUN_02054820 - readable. matched: src/arm9/FUN_02054820.c
/* Enter DCF child communication mode from CHILD state with the supplied receive buffer. */
#include "psz_nitro_arm_v5.h"

s32 WM_StartDCF(void *callback, void *recv_buf, u32 recv_size)
{
    WMArm9Work *arm9_work = WM_GetSystemWork();
    s32 err_code = WMi_CheckStateEx(1, WM_STATE_CHILD);
    if (err_code)
        return err_code;
    DC_InvalidateRange(&arm9_work->status->dcf_flag, 4);
    if (arm9_work->status->dcf_flag == 1)
        return WM_ERRCODE_ILLEGAL_STATE;
    if (recv_size < WM_DCF_MIN_BUF_SIZE)
        return WM_ERRCODE_INVALID_PARAM;
    if (!recv_buf)
        return WM_ERRCODE_INVALID_PARAM;
    DC_StoreRange(recv_buf, recv_size);
    WMi_SetCallbackTable(WM_APIID_START_DCF, callback);
    err_code = WMi_SendCommand(WM_APIID_START_DCF, 2, recv_buf, recv_size);
    if (!err_code)
        return WM_ERRCODE_OPERATING;
    return err_code;
}
