// FUN_0205ef3c - readable. matched: src/arm9/FUN_0205ef3c.c
/* Transfer data into sub-engine BG1 screen VRAM using GX default DMA above threshold or CPU copy. */
#include "psz_nitro_arm_v4.h"

void GXS_LoadBG1Scr(const void *src, u32 offset, u32 size)
{
    u32 vram_base = G2S_GetBG1ScrPtr();
    u32 dma_ch = g_GxDefaultDmaNo;
    if (dma_ch != GX_DMA_NOT_USE && size > GX_DMA16_THRESHOLD)
        MI_DmaCopy16(dma_ch, src, N4_ADDR_ADD(vram_base, offset), size);
    else
        MI_CpuCopy16(src, N4_ADDR_ADD(vram_base, offset), size);
}
