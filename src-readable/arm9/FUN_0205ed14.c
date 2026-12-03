// FUN_0205ed14 - readable. matched: src/arm9/FUN_0205ed14.c
/* Transfer data into sub-engine OAM using GX default DMA above threshold or CPU copy. */
#include "psz_nitro_arm_v4.h"

void GXS_LoadOAM(const void *src, u32 offset, u32 size)
{
    u32 dma_ch = g_GxDefaultDmaNo;
    if (dma_ch != GX_DMA_NOT_USE && size > GX_DMA32_THRESHOLD)
        MI_DmaCopy32(dma_ch, src, N4_ADDR_ADD(HW_OAM_SUB_BASE, offset), size);
    else
        MI_CpuCopy32(src, N4_ADDR_ADD(HW_OAM_SUB_BASE, offset), size);
}
