// FUN_0205f4bc - readable. matched: src/arm9/FUN_0205f4bc.c
/* Transfer main BG extended palette data into LCDC VRAM using default DMA or CPU copy. */
#include <psz_nns_g3d.h>

void GX_LoadBGExtPltt(const void *src, u32 dest_offset, u32 size)
{
    u32 dest_addr = (g_GxExtPlttState.bg_vram_base + dest_offset) - g_GxExtPlttState.bg_offset_bias;
    u32 dma_chan = g_GxDefaultDmaChannel;

    if (dma_chan != GX_DMA_NOT_USE)
        MI_DmaCopy32Async(dma_chan, src, NNS3D_TO_PTR(dest_addr), size, 0, 0);
    else
        MI_CpuCopy32(src, NNS3D_TO_PTR(dest_addr), size);
}
