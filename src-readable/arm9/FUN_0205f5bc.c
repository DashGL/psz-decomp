// FUN_0205f5bc - readable. matched: src/arm9/FUN_0205f5bc.c
/* Transfer main OBJ extended palette data into LCDC VRAM using default DMA or CPU copy. */
#include <psz_nns_g3d.h>

void GX_LoadOBJExtPltt(const void *src, u32 dest_offset, u32 size)
{
    u32 vram_base = g_GxExtPlttState.obj_vram_base, dma_chan = g_GxDefaultDmaChannel;

    if (dma_chan != GX_DMA_NOT_USE)
        MI_DmaCopy32Async(dma_chan, src, NNS3D_TO_PTR(vram_base + dest_offset), size, 0, 0);
    else
        MI_CpuCopy32(src, NNS3D_TO_PTR(vram_base + dest_offset), size);
}
