// FUN_02054680 - readable. matched: src/arm9/FUN_02054680.c
/* Validate and enqueue a Multi-Play data packet to a destination port and priority queue. */
#include "psz_nitro_arm_v5.h"

s32 WM_SetMPDataToPortEx(void *callback, void *arg, void *send_data, u32 send_size,
                         u16 dest_bitmap, u16 port, u16 prio)
{
    s32 child_bitmap = 1;
    WMStatus *wm_status = WM_GetSystemWork()->status;
    s32 err_code = WMi_CheckStateEx(2, WM_STATE_MP_PARENT, WM_STATE_MP_CHILD);
    if (err_code)
        return err_code;
    DC_InvalidateRange(&wm_status->mp_role_aid, 2);
    if (wm_status->mp_role_aid == 0) {
        DC_InvalidateRange(&wm_status->mp_child_bitmap, 2);
        child_bitmap = wm_status->mp_child_bitmap;
        DC_InvalidateRange(&wm_status->mp_send_buf_size, 2);
    }
    if (!send_data)
        return WM_ERRCODE_INVALID_PARAM;
    if (!child_bitmap)
        return WM_ERRCODE_NO_CHILD;
    DC_InvalidateRange(&wm_status->mp_send_buf, 2);
    if (send_data == wm_status->mp_send_buf)
        return WM_ERRCODE_INVALID_PARAM;
    if (send_size > WM_MP_MAX_DATA_SIZE)
        return WM_ERRCODE_INVALID_PARAM;
    if (send_size == 0)
        return WM_ERRCODE_INVALID_PARAM;
    DC_StoreRange(send_data, send_size);
    err_code = WMi_SendCommand(WM_APIID_SET_MP_DATA, 7, send_data, send_size,
                               dest_bitmap, port, prio, callback, arg);
    if (!err_code)
        err_code = WM_ERRCODE_OPERATING;
    return err_code;
}
