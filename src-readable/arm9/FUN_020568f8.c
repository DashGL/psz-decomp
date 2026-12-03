// FUN_020568f8 - readable. matched: src/arm9/FUN_020568f8.c
/* Complete a CARD ROM read page, invoke any continuation or release locks, wake waiters, and fire callback. */
#include "psz_arm_tail_v1.h"

void CARDi_OnReadPageDone(void)
{
    void *ctx_ptr = &g_CardRomStat;
    At1CardDoneCbInt done_cb;
    int done_arg;
    int irq_state;

    if (CARDi_CopyFromCache(ctx_ptr))
        AT1_CARD_ROM_STAT(ctx_ptr)->read_func(AT1_CARD_ROM_STAT(ctx_ptr));
    ctx_ptr = &g_CardCommonWork;
    CARDi_SetRomAccessTime(CARDi_GetCurrentRomId());
    AT1_CARD_WORK(ctx_ptr)->result_buf->result = CARD_RESULT_SUCCESS;
    done_cb = AT1_CARD_CALL_DONE_INT(AT1_CARD_WORK(ctx_ptr));
    done_arg = AT1_CARD_WORK(ctx_ptr)->callback_arg;
    irq_state = AT1_OS_DisableInterrupts();
    AT1_CARD_WORK(ctx_ptr)->flags &= ~CARD_STAT_CLEAR_MASK;
    OS_WakeupThreadDirect(&AT1_CARD_WORK(ctx_ptr)->busy_queue);
    if (AT1_CARD_WORK(ctx_ptr)->flags & CARD_STAT_TASK_WAKEUP)
        OS_WakeupThreadDirectSingle(AT1_CARD_LOCK_THREAD_ADDR(AT1_CARD_WORK(ctx_ptr)));
    AT1_OS_RestoreInterrupts(irq_state);
    if (done_cb)
        done_cb(done_arg);
}
