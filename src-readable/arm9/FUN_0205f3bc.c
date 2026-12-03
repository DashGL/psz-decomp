// FUN_0205f3bc - readable. matched: src/arm9/FUN_0205f3bc.c
/* Copy Sub Engine BG palette data into palette RAM via default DMA (>48B) or CPU 32-bit copy. */
#include "psz_nitro_arm_v5.h"

void GXS_LoadBGPltt(const void *src, u32 offset, u32 size)
{
    u32 pltt_base = GXS_GetBGPlttPtr();
    u32 dma_no = g_GxDefaultDmaNo;
    if (dma_no != GX_DMA_NOT_USE && size > GX_DMA_MIN_COPY_BYTES)
        MI_DmaCopy32(dma_no, src, N5_ADDR_ADD(pltt_base, offset), size);
    else
        MI_CpuCopy32(src, N5_ADDR_ADD(pltt_base, offset), size);
}
