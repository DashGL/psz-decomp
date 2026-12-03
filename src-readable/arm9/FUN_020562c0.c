// FUN_020562c0 - readable. matched: src/arm9/FUN_020562c0.c
/* Identify the game-card save backup device type via ARM7 PXI commands under the CARD busy lock. */
#include "psz_arm_tail_v1.h"

static inline void At1_CardUnlockBackup(At1CardCommonWork *work)
{
    At1CardDoneCbPtr done_cb = AT1_CARD_CALL_DONE_PTR(work);
    void *done_arg = AT1_PTR(work->callback_arg);
    int irq_state = AT1_OS_DisableInterrupts();

    work->flags &= ~CARD_STAT_CLEAR_MASK;
    OS_WakeupThreadDirect(&work->busy_queue);
    if (work->flags & CARD_STAT_TASK_WAKEUP)
        OS_WakeupThreadDirectSingle(AT1_CARD_LOCK_THREAD_ADDR(work));
    AT1_OS_RestoreInterrupts(irq_state);
    if (done_cb)
        done_cb(done_arg);
}

int CARD_IdentifyBackup(int backup_type)
{
    At1CardCommonWork *work = &g_CardCommonWork;
    int irq_state;

    AT1_CARD_NOTIFY_FN(g_CardInitFuncToken);
    if (!backup_type)
        OS_Terminate();
    CARDi_CheckValidity();
    irq_state = AT1_OS_DisableInterrupts();
    while (work->flags & CARD_STAT_BUSY)
        OS_SleepThread(&work->busy_queue);
    work->flags |= CARD_STAT_BUSY;
    work->callback = 0;
    work->callback_arg = 0;
    AT1_OS_RestoreInterrupts(irq_state);
    CARDi_IdentifyBackupCore(backup_type);
    g_CardCommonWork.cur_thread = g_OsThreadGlobal.current_thread_raw;
    CARDi_RequestPxi(work, 2, 1);
    work->result_buf->src_offset = 0;
    work->result_buf->dst_ptr = AT1_CARD_SCRATCH_BYTE(work);
    work->result_buf->byte_len = 1;
    CARDi_RequestPxi(work, 6, 1);
    At1_CardUnlockBackup(work);
    return AT1_BOOL(work->result_buf->result == CARD_RESULT_SUCCESS);
}
