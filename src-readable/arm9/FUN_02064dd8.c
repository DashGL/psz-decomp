// FUN_02064dd8 - readable. matched: src/arm9/FUN_02064dd8.c
/* Copy memory synchronously via ARM9 DMA channel using 32-bit word transfers. */
#include <psz_nitro_arm_v2.h>

void MI_DmaCopy32(u32 dma_no, const void *src, void *dest, u32 size)
{
    MIi_CheckDma0SourceAddress(dma_no, src, size, 0);
    if (!size)
        return;
    {
        Vu32 *dma_cnt = HW_DMA_CNT_PTR(dma_no);
        while (MI_IS_DMA_BUSY(dma_cnt)) {}
        MIi_DmaSetParams(dma_no, src, dest, (size >> 2) | MI_DMA_32BIT_MODE);
        while (MI_IS_DMA_BUSY(dma_cnt)) {}
    }
}
