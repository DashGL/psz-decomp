// FUN_0205fb40 - readable. matched: src/arm9/FUN_0205fb40.c
/* Transfer clear-image color plane data into LCDC VRAM via default DMA or CPU copy. */
#include <psz_nns_g3d.h>

void GX_LoadClearImageColor(const void *src, u32 size)
{
    u32 dma_chan = g_GxDefaultDmaChannel, vram_base = g_GxTexLoadState.clear_img_base;

    if (dma_chan != GX_DMA_NOT_USE)
        MI_DmaCopy32Async(dma_chan, src, NNS3D_TO_PTR(vram_base), size, 0, 0);
    else
        MI_CpuCopy32(src, NNS3D_TO_PTR(vram_base), size);
}
