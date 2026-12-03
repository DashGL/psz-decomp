// FUN_0205362c - readable. matched: src/arm9/FUN_0205362c.c
/* Compute the 32-byte-aligned Multi-Play send buffer size for the active WM configuration. */
#include "psz_nitro_arm_v5.h"

u32 WM_GetMPSendBufferSize(void)
{
    WMArm9Work *arm9_work = WM_GetSystemWork();
    WMStatus *wm_status;
    if (WMi_CheckStateEx(2, WM_STATE_PARENT, WM_STATE_CHILD))
        return 0;
    DC_InvalidateRange(&arm9_work->status->mp_flag, 4);
    wm_status = arm9_work->status;
    if (wm_status->mp_flag == 1)
        return 0;
    DC_InvalidateRange(&wm_status->mp_max_send_size, 4);
    wm_status = arm9_work->status;
    return N5_ALIGN32(wm_status->mp_max_send_size);
}
