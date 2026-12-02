// FUN_0205fba8 - readable. matched: src/arm9/FUN_0205fba8.c
/* Transfer clear-image depth plane data into LCDC VRAM at +0x20000 via DMA or CPU copy. */
#include <psz_nns_g3d.h>

void GX_LoadClearImageDepth(const void *src, u32 size)
{
    u32 vram_base = g_GxTexLoadState.clear_img_base;
    u32 dma_chan = g_GxDefaultDmaChannel;

    if (dma_chan != GX_DMA_NOT_USE)
        MI_DmaCopy32Async(dma_chan, src, NNS3D_TO_PTR(vram_base + NNS3D_CLEAR_DEPTH_OFFSET), size, 0, 0);
    else
        MI_CpuCopy32(src, NNS3D_TO_PTR(vram_base + NNS3D_CLEAR_DEPTH_OFFSET), size);
}
