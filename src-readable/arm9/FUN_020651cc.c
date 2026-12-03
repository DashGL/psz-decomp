// FUN_020651cc - readable. matched: src/arm9/FUN_020651cc.c
/* Start an asynchronous GX FIFO DMA transfer, chaining completion through the GX FIFO half-empty IRQ. */
#include "psz_arm_tail_v1.h"

void MI_SendGXCommandAsync(int dma_no, int src, int len, void (*callback)(int), int callback_arg)
{
    int irq_state;

    if (!len) {
        if (callback)
            callback(callback_arg);
        return;
    }
    while (AT1_MI_IsGxDmaBusy()) {}
    while (AT1_MI_IsGxFifoWaiting()) {}
    g_MiGxDmaWork.is_busy = 1;
    g_MiGxDmaWork.dma_no = dma_no;
    g_MiGxDmaWork.src_addr = src;
    g_MiGxDmaWork.byte_size = len;
    g_MiGxDmaWork.callback = AT1_INT(callback);
    g_MiGxDmaWork.callback_arg = callback_arg;
    MI_SendGXCommandAsyncCore(dma_no, src, len, 0);
    MI_WaitDma(dma_no);
    irq_state = AT1_OS_DisableInterrupts();
    g_MiGxDmaWork.saved_fifo_cond = (AT1_REG_GXSTAT & AT1_GXSTAT_FIFO_IRQ_MASK) >> 30;
    g_MiGxDmaWork.saved_irq_handler = OS_GetIrqFunction(MI_GX_FIFO_IRQ_MASK);
    AT1_REG_GXSTAT = (AT1_REG_GXSTAT & ~AT1_GXSTAT_FIFO_IRQ_MASK) | AT1_GXSTAT_FIFO_IRQ_LESS_HALF;
    OS_SetIrqFunction(MI_GX_FIFO_IRQ_MASK, AT1_INT(MIi_GxFifoIrqCallback));
    OS_EnableIrqMask(MI_GX_FIFO_IRQ_MASK);
    MIi_GxFifoIrqCallback();
    AT1_OS_RestoreInterrupts(irq_state);
}
