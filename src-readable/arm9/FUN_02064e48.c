// FUN_02064e48 - readable. matched: src/arm9/FUN_02064e48.c
/* Copy memory synchronously via ARM9 DMA channel using 16-bit halfword transfers. */
#include <psz_nitro_arm_v2.h>

void MI_DmaCopy16(u32 dma_no, const void *src, void *dest, u32 size)
{
    if (!size)
        return;
    MIi_CheckDma0SourceAddress(dma_no, src, size, 0);
    {
        Vu32 *dma_cnt = HW_DMA_CNT_PTR(dma_no);
        while (MI_IS_DMA_BUSY(dma_cnt)) {}
        MIi_DmaSetParams(dma_no, src, dest, (size >> 1) | MI_DMA_ENABLE_BIT);
        while (MI_IS_DMA_BUSY(dma_cnt)) {}
    }
}
