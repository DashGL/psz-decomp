// FUN_02065d44 - readable. matched: src/arm9/FUN_02065d44.c
/* Register a one-shot DMA completion interrupt callback and enable its IRQ mask bit. */
#include <psz_nitro_arm_v2.h>

void OSi_EnterDmaCallback(u32 dma_no, OSIrqCallback callback, void *arg)
{
    u32 prev_mask;

    g_OSIrqCallbackTable[dma_no].func = callback;
    g_OSIrqCallbackTable[dma_no].arg = arg;
    prev_mask = OS_EnableIrqMask(1u << (dma_no + OS_IRQ_DMA_FIRST));
    g_OSIrqCallbackTable[dma_no].enable = prev_mask & (1u << (dma_no + OS_IRQ_DMA_FIRST));
}
