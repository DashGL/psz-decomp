// FUN_0205edc4 - readable. matched: src/arm9/FUN_0205edc4.c
/* Load OBJ character tile data into Sub 2D engine OBJ VRAM (0x06600000) via DMA or CPU copy. */
#include "psz_nitro_arm_v3.h"
#pragma opt_propagation off

void GXS_LoadOBJ(const void *src_data, u32 vram_offset, u32 byte_size)
{
    u32 vram_base = HW_OBJ_VRAM_SUB_BASE;
    u32 dma_no = g_GxDefaultDmaNo;
    if (dma_no != GX_DMA_NOT_USE && byte_size > GX_DMA_THRESHOLD_BYTES)
        MI_DmaCopy32(dma_no, src_data, HW_VRAM_OFFSET_PTR(vram_base, vram_offset), byte_size);
    else
        MI_CpuCopy32(src_data, HW_VRAM_OFFSET_PTR(vram_base, vram_offset), byte_size);
}
