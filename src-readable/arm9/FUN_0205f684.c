// FUN_0205f684 - readable. matched: src/arm9/FUN_0205f684.c
/* Transfer sub-screen BG extended palette data into LCDC bank H via DMA or CPU copy. */
#include <psz_nns_g3d.h>

void GXS_LoadBGExtPltt(const void *src, u32 dest_offset, u32 size)
{
    u32 dma_chan = g_GxDefaultDmaChannel, vram_base = NNS3D_VRAM_LCDC_H_BASE;

    if (dma_chan != GX_DMA_NOT_USE)
        MI_DmaCopy32Async(dma_chan, src, NNS3D_TO_PTR(vram_base + dest_offset), size, 0, 0);
    else
        MI_CpuCopy32(src, NNS3D_TO_PTR(vram_base + dest_offset), size);
}
