// FUN_0205fa00 - readable. matched: src/arm9/FUN_0205fa00.c
/* Transfer texture palette data into LCDC VRAM via default DMA or CPU copy. */
#include <psz_nns_g3d.h>

void GX_LoadTexPltt(const void *src, u32 dest_offset, u32 size)
{
    u32 dma_chan = g_GxDefaultDmaChannel, vram_base = g_GxTexLoadState.tex_pltt_base;

    if (dma_chan != GX_DMA_NOT_USE)
        MI_DmaCopy32Async(dma_chan, src, NNS3D_TO_PTR(vram_base + dest_offset), size, 0, 0);
    else
        MI_CpuCopy32(src, NNS3D_TO_PTR(vram_base + dest_offset), size);
}
