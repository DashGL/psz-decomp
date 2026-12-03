// FUN_02065010 - readable. matched: src/arm9/FUN_02065010.c
/* Wait until an ARM9 DMA channel completes and apply the DMA0 hardware workaround. */
#include <psz_nitro_arm_v2.h>

void MI_WaitDma(u32 dma_no)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    Vs32 *dma_cnt = HW_DMA_CNT_SIGNED_PTR(dma_no);

    do {
    } while (MI_IS_DMA_BUSY(dma_cnt));

    if (!dma_no)
        MI_DMA0_WORKAROUND(dma_no);

    OS_RestoreInterrupts(prev_irq);
}
