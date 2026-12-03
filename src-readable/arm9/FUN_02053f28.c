// FUN_02053f28 - readable. matched: src/arm9/FUN_02053f28.c
/* Start Wireless Manager parent mode from IDLE, clearing parent AID bitmaps first. */
#include "psz_nitro_arm_v4.h"

s32 WM_StartParentEx(void *callback, u32 power_save)
{
    WMArm9Buf *arm9_buf;
    s32 err_code = WMi_CheckStateEx(1, WM_STATE_IDLE);
    if (err_code)
        return err_code;
    arm9_buf = WM_GetSystemWork();
    arm9_buf->mp_ready_bitmap = 0;
    arm9_buf->connected_aid_bitmap = 0;
    WMi_SetCallbackTable(WM_APIID_START_PARENT, callback);
    err_code = WMi_SendCommand(WM_APIID_START_PARENT, 1, power_save);
    return err_code ? err_code : WM_ERRCODE_OPERATING;
}
