// FUN_02064f78 - readable. matched: src/arm9/FUN_02064f78.c
/* Start an asynchronous 32-bit DMA memory copy with an optional completion IRQ callback. */
#include "psz_nitro_arm_v5.h"

void MI_DmaCopy32Async(s32 dma_no, const void *src, void *dest, u32 size, void (*callback)(void *), void *arg)
{
    MIi_CheckDma0SourceAddress(dma_no, src, size, 0);
    if (size == 0) {
        if (!callback)
            return;
        callback(arg);
        return;
    }
    MI_WaitDma(dma_no);
    if (callback) {
        OSi_SetDmaCallback(dma_no, N5_FN_PTR(callback), arg);
        MIi_DmaSetParams_src32(dma_no, src, dest, (size >> 2) | MI_DMA_COPY32_IRQ_CTRL);
        return;
    }
    MIi_DmaSetParams_src32(dma_no, src, dest, (size >> 2) | MI_DMA_COPY32_CTRL);
}
