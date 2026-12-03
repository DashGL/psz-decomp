// FUN_020653d0 - readable. matched: src/arm9/FUN_020653d0.c
/* Initiate a hardware GXFIFO-triggered asynchronous DMA transfer of a 3D command list. */
#include "psz_nitro_arm_v5.h"

void MI_SendGXCommandAsyncFast(s32 dma_no, const void *src, u32 size, void (*callback)(void *), void *arg)
{
    if (size == 0) {
        if (callback)
            callback(arg);
        return;
    }
    while (MIi_IsGxDmaBusy()) {
    }
    g_MiGxDmaState.busy = 1;
    g_MiGxDmaState.dma_no = dma_no;
    g_MiGxDmaState.callback = callback;
    g_MiGxDmaState.arg = arg;
    MIi_CheckAnotherAutoDMA(dma_no, MI_DMA_TIMING_GXFIFO);
    MIi_CheckDma0SourceAddress(dma_no, src, size, 0);
    MI_WaitDma(dma_no);
    OSi_SetDmaCallback(dma_no, N5_FN_PTR(MIi_SendGXCommandFastDone), 0);
    MIi_DmaSetParams_src32(dma_no, src, N5_PTR(N5_REG_GXFIFO_ADDR), (size >> 2) | MI_DMA_GX_FAST_IRQ_CTRL);
}
