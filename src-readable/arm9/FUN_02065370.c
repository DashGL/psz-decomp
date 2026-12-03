// FUN_02065370 - readable. matched: src/arm9/FUN_02065370.c
/* Complete a GX FIFO DMA transfer by restoring GXSTAT IRQ settings and firing the user callback. */
#include <psz_nitro_arm_v2.h>

void MIi_DmaCallbackForSendGXCommand(void)
{
    MIDmaCallback cb_fn;
    void *cb_arg;

    OS_DisableIrqMask(MI_DMA_GXFIFO_IRQ_MASK);
    HW_REG_GXSTAT = (g_MiGxDmaState.saved_fifo_mode << 30) | (HW_REG_GXSTAT & ~MI_DMA_GXFIFO_MODE_MASK);
    OS_SetIrqFunction(MI_DMA_GXFIFO_IRQ_MASK, g_MiGxDmaState.saved_irq_handler);
    g_MiGxDmaState.busy = 0;
    cb_fn = g_MiGxDmaState.callback;
    cb_arg = g_MiGxDmaState.callback_arg;
    if (cb_fn)
        cb_fn(cb_arg);
}
