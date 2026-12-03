// FUN_02052f9c - readable. matched: src/arm9/FUN_02052f9c.c
/* Verify Wireless Manager is initialized and powered beyond the STOP state. */
#include "psz_nitro_arm_v4.h"

s32 WMi_CheckIdle(void)
{
    s32 err_code = WMi_CheckInitialized();
    if (err_code)
        return err_code;
    DC_InvalidateRange(g_WmGlobal.arm9_buf->status, WM_STATUS_STATE_BYTES);
    return g_WmGlobal.arm9_buf->status->state <= WM_STATE_STOP
        ? WM_ERRCODE_ILLEGAL_STATE : WM_ERRCODE_SUCCESS;
}
