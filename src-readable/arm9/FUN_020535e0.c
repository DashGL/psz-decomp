// FUN_020535e0 - readable. matched: src/arm9/FUN_020535e0.c
/* Invalidate the shared WMStatus buffer cache and copy 2000 bytes into the caller buffer. */
#include "psz_nitro_arm_v4.h"

s32 WM_ReadStatus(void *status_out)
{
    WMArm9Buf *arm9_buf = WM_GetSystemWork();
    s32 err_code = WMi_CheckInitialized();
    if (err_code)
        return err_code;
    if (!status_out)
        return WM_ERRCODE_INVALID_PARAM;
    DC_InvalidateRange(arm9_buf->status, WM_STATUS_BUF_SIZE);
    MI_CpuCopyFast(arm9_buf->status, status_out, WM_STATUS_BUF_SIZE);
    return WM_ERRCODE_SUCCESS;
}
