// FUN_02064eb4 - readable. matched: src/arm9/FUN_02064eb4.c
/* Start an asynchronous 32-bit DMA fill with an optional completion IRQ callback. */
#include "psz_nitro_arm_v5.h"

void MI_DmaFill32Async(s32 dma_no, u32 dest, s32 fill_val, u32 size, void (*callback)(void *), void *arg)
{
    if (size == 0) {
        if (callback)
            callback(arg);
        return;
    }
    MI_WaitDma(dma_no);
    if (callback) {
        OSIntrMode prev_irq;
        OSi_SetDmaCallback(dma_no, N5_FN_PTR(callback), arg);
        prev_irq = OS_DisableInterrupts();
        N5_REG_DMA_FILL(dma_no) = fill_val;
        MIi_DmaSetParams_noInt_src32(dma_no, N5_REG_DMA_FILL_U32(dma_no), dest, (size >> 2) | MI_DMA_FILL32_IRQ_CTRL);
        OS_RestoreInterrupts(prev_irq);
    } else {
        OSIntrMode prev_irq = OS_DisableInterrupts();
        N5_REG_DMA_FILL(dma_no) = fill_val;
        MIi_DmaSetParams_noInt_src32(dma_no, N5_REG_DMA_FILL_U32(dma_no), dest, (size >> 2) | MI_DMA_FILL32_CTRL);
        OS_RestoreInterrupts(prev_irq);
    }
}
