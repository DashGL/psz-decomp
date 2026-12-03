// FUN_020dd0c8 - readable. matched: src/arm9/FUN_020dd0c8.c
/* Release the allocated DWC BM WCM and configuration work buffers if present. */
#include "psz_upper_v5.h"

void DwcBm_FreeWorkBuffers(void)
{
    if (g_DwcBmPtrs[1]) {
        DwcMem_Free(DWC_BM_ALLOC_TYPE, g_DwcBmPtrs[1], 0);
        g_DwcBmPtrs[1] = 0;
    }
    if (g_DwcBmPtrs[0]) {
        DwcMem_Free(DWC_BM_ALLOC_TYPE, g_DwcBmPtrs[0], 0);
        g_DwcBmPtrs[0] = 0;
    }
}
