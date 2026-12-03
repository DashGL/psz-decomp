// FUN_020561b0 - readable. matched: src/arm9/FUN_020561b0.c
/* Submit a synchronous or asynchronous CARD backup transfer request after waiting for the busy flag. */
#include "psz_arm_tail_v1.h"
#pragma opt_propagation off

int CARD_TransferBackup(int src, int dst, int len, int cb, int cb_arg, int is_async, int req_type, int retry_cnt, int req_mode)
{
    At1CardCommonWork *work = &g_CardCommonWork;
    int irq_state;

    AT1_CardNotifyInit(g_CardInitToken);
    irq_state = AT1_OS_DisableInterrupts();
    while (work->flags & CARD_STAT_BUSY)
        OS_SleepThread(&work->busy_queue);
    work->flags |= CARD_STAT_BUSY;
    work->callback = cb;
    work->callback_arg = cb_arg;
    AT1_OS_RestoreInterrupts(irq_state);
    work->src_addr = src;
    work->dst_addr = dst;
    work->length = len;
    work->req_type = req_type;
    work->retry_count = retry_cnt;
    work->req_mode = req_mode;
    if (is_async) {
        CARDi_StartTask(CARDi_BackupTaskProc);
        return 1;
    }
    g_CardCommonWork.cur_thread = g_OsThreadGlobal.current_thread_raw;
    CARDi_BackupTaskProc(work);
    return work->result_buf->result == CARD_RESULT_SUCCESS;
}
