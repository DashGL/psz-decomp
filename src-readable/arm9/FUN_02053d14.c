// FUN_02053d14 - readable. matched: src/arm9/FUN_02053d14.c
/* Initialize Wireless Manager in standard transmit-enabled mode via WM_InitializeForListening. */
#include "psz_nitro_arm_v4.h"

s32 WM_Initialize(u32 wm_sys_buf, u32 callback, u32 dma_no)
{
    return WM_InitializeForListening(wm_sys_buf, callback, dma_no, 0);
}
