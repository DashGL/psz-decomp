// FUN_02064d58 - readable. matched: src/arm9/FUN_02064d58.c
/* Perform a synchronous 32-bit DMA fill using the channel's hardware fill register. */
#include "psz_nitro_arm_v5.h"

void MI_DmaFill32(s32 dma_no, s32 dest, s32 fill_val, u32 size)
{
    N5Vu32 *dma_cnt_reg;
    OSIntrMode prev_irq;
    if (size == 0)
        return;
    dma_cnt_reg = N5_REG_DMA_CNT(dma_no);
    while (N5_DMA_IS_BUSY(dma_cnt_reg)) {
    }
    prev_irq = OS_DisableInterrupts();
    N5_REG_DMA_FILL(dma_no) = fill_val;
    MIi_DmaSetParams_wait_src32(dma_no, N5_REG_DMA_FILL_ADDR(dma_no), dest, (size >> 2) | MI_DMA_FILL32_CTRL);
    OS_RestoreInterrupts(prev_irq);
    while (N5_DMA_IS_BUSY(dma_cnt_reg)) {
    }
}
