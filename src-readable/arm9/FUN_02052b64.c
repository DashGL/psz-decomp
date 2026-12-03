// FUN_02052b64 - readable. matched: src/arm9/FUN_02052b64.c
/* Initialize Wireless Manager with the default 0xf00-byte system buffer and clear scan count. */
#include "psz_nitro_arm_v3.h"

s32 WM_Init(void *wm_sys_buf, void *dma_channel)
{
    s32 err_code = WMi_Init(wm_sys_buf, dma_channel, WM_SYSTEM_BUF_SIZE);
    if (!err_code)
        g_WmInitWork.status->scan_count = 0;
    return err_code;
}
