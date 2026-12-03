// FUN_02065a0c - readable. matched: src/arm9/FUN_02065a0c.c
/* Start a hardware-triggered 32-bit Game Card DMA transfer on an ARM9 DMA channel. */
#include <psz_nitro_arm_v2.h>

void MI_CardDmaCopy32(u32 dma_no, const void *src, void *dest, u32 size)
{
    MIi_CheckAnotherAutoDMA(dma_no, NITRO_U32(-1));
    MIi_CheckDma0SourceAddress(dma_no, src, size, MI_DMA_CARD_DIR_FLAG);
    if (!size)
        return;
    {
        Vu32 *dma_cnt = HW_DMA_CNT_PTR(dma_no);
        while (MI_IS_DMA_BUSY(dma_cnt)) {}
        MIi_DmaSetParams_wait_noInt(dma_no, src, dest, MI_DMA_CARD_MODE);
    }
}
