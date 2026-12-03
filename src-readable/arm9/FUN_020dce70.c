// FUN_020dce70 - readable. matched: src/arm9/FUN_020dce70.c
/* Allocate and zero-initialize the DWC BM WCM and configuration work buffers. */
#include "psz_upper_v5.h"

s32 DwcBm_AllocWorkBuffers(s32 initial_mode)
{
    g_DwcBmState.wcm_buf = DwcMem_Alloc(DWC_BM_ALLOC_TYPE, DwcBm_GetWcmWorkSize());
    g_DwcBmState.config_buf = DwcMem_Alloc(DWC_BM_ALLOC_TYPE, DWC_BM_CONFIG_BUF_SIZE);
    Upper5_MiCpuFill8(g_DwcBmState.config_buf, 0, DWC_BM_CONFIG_BUF_SIZE);
    *g_DwcBmState.config_buf = initial_mode;
    g_DwcBmState.active_flag = 0;
    return 1;
}
