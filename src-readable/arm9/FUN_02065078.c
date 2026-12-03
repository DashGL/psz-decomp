// FUN_02065078 - readable. matched: src/arm9/FUN_02065078.c
/* Stop an active ARM9 DMA channel, flush pipeline delay reads, and apply DMA0 workaround. */
#include <psz_nitro_arm_v2.h>

void MI_StopDma(u32 dma_no)
{
    OSIntrMode prev_irq = OS_DisableInterrupts();
    Vu16 *dma_cnt_hi = HW_DMA_CNT_HI_PTR(dma_no);

    *dma_cnt_hi &= ~MI_DMA_STOP_TIMING_MASK;
    *dma_cnt_hi &= ~MI_DMA_STOP_ENABLE_MASK;
    MI_DMA_STOP_SYNC_READ(dma_cnt_hi);

    if (!dma_no)
        MI_DMA0_WORKAROUND(dma_no);

    OS_RestoreInterrupts(prev_irq);
}
