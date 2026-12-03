// FUN_02064388 - readable. matched: src/arm9/FUN_02064388.c
/* Transmit Multiboot MP payload on port 1 (priority 3) via WM_SetMPDataToPort and report errors. */
#include "psz_nitro_arm_v3.h"

s32 MBi_SendMpPortData(s32 callback, s32 send_buf, s32 send_size, s32 unused_param, u16 dest_bitmap)
{
    s32 err_code = WM_SetMPDataToPort(callback, 0, send_buf, send_size, dest_bitmap, 1, 3);
    MBi_ReportWmError(MB_WM_ERR_CALLBACK_ID_SET_MP, err_code);
    return err_code;
}
