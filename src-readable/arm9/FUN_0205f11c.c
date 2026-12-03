// FUN_0205f11c - readable. matched: src/arm9/FUN_0205f11c.c
/* Transfer data into main-engine BG0 character VRAM using GX default DMA above threshold or CPU copy. */
#include "psz_nitro_arm_v4.h"

void GX_LoadBG0Char(const void *src, u32 offset, u32 size)
{
    u32 vram_base = G2_GetBG0CharPtr();
    u32 dma_ch = g_GxDefaultDmaNo;
    if (dma_ch != GX_DMA_NOT_USE && size > GX_DMA32_THRESHOLD)
        MI_DmaCopy32(dma_ch, src, N4_ADDR_ADD(vram_base, offset), size);
    else
        MI_CpuCopy32(src, N4_ADDR_ADD(vram_base, offset), size);
}
