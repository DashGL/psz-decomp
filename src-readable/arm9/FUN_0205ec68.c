// FUN_0205ec68 - readable. matched: src/arm9/FUN_0205ec68.c
/* Transfer data into sub-engine OBJ palette RAM using GX default DMA above threshold or CPU copy. */
#include "psz_nitro_arm_v4.h"

void GXS_LoadOBJPltt(const void *src, u32 offset, u32 size)
{
    u32 dma_ch = g_GxDefaultDmaNo;
    if (dma_ch != GX_DMA_NOT_USE && size > GX_DMA16_THRESHOLD)
        MI_DmaCopy16(dma_ch, src, N4_ADDR_ADD(HW_OBJ_PLTT_SUB_BASE, offset), size);
    else
        MI_CpuCopy16(src, N4_ADDR_ADD(HW_OBJ_PLTT_SUB_BASE, offset), size);
}
