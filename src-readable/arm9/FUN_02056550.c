// FUN_02056550 - readable. matched: src/arm9/FUN_02056550.c
/* CARD ROM DMA completion ISR: stop DMA, advance by 512 bytes, and either start next page or finalize transfer. */
#include "psz_arm_tail_v1.h"
#pragma opt_propagation off

static inline int At1_CardAdvanceRomPage(void)
{
    At1CardCommonWork *work = &g_CardCommonWork;
    work->src_addr += CARD_ROM_PAGE_SIZE;
    work->dst_addr += CARD_ROM_PAGE_SIZE;
    work->length -= CARD_ROM_PAGE_SIZE;
    return AT1_BOOL(work->length);
}

void CARDi_OnReadPageDmaDone(void)
{
    MI_StopDma(g_CardCommonWork.dma_no);
    if (!At1_CardAdvanceRomPage()) {
        At1CardCommonWork *work;
        At1CardDoneCbInt done_cb;
        int done_arg;

        OS_DisableIrqMask(CARD_IRQ_MASK_DATA_TRANSFER);
        OS_ClearIrqCheckFlag(CARD_IRQ_MASK_DATA_TRANSFER);
        work = &g_CardCommonWork;
        CARDi_SetRomAccessTime(CARDi_GetCurrentRomId());
        work->result_buf->result = CARD_RESULT_SUCCESS;
        done_cb = AT1_CARD_CALL_DONE_INT(work);
        done_arg = work->callback_arg;
        {
            int irq_state = AT1_OS_DisableInterrupts();
            work->flags &= ~CARD_STAT_CLEAR_MASK;
            OS_WakeupThreadDirect(&work->busy_queue);
            if (work->flags & CARD_STAT_TASK_WAKEUP)
                OS_WakeupThreadDirectSingle(AT1_CARD_LOCK_THREAD_ADDR(work));
            AT1_OS_RestoreInterrupts(irq_state);
        }
        if (done_cb)
            done_cb(done_arg);
    } else
        CARDi_StartDmaNextPage();
}
